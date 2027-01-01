#include "precomp.hxx"
#include "ncevents.h"
#include <sccrypt.h>
#include <stdio.h>
#include <stdarg.h>

/* The service database only supports LocalSystem. Refuse credentials. */
DWORD ScDecryptPassword(SC_RPC_HANDLE, LPBYTE, DWORD, LPWSTR *password)
{
    *password = NULL;
    return ERROR_NOT_SUPPORTED;
}

/* XP normally routes these events through a WMI consumer. Keep the event
 * IDs, insertion strings and caller SID, and send them directly to EventLog.
 * Never make a synchronous RPC from under the service database lock. */
struct EventFormat {
    DWORD id;
    WORD type;
    const char *fields;
};

static const EventFormat formats[] = {
#include "events.inc"
};
C_ASSERT(sizeof(formats) / sizeof(formats[0]) == NCE_InvalidIndex);

struct ServiceEvent {
    const EventFormat *format;
    WORD count;
    PSID user;
    DWORD sid[SECURITY_MAX_SID_SIZE / sizeof(DWORD)];
    LPCWSTR strings[5];
};

static DWORD WINAPI WriteEvent(void *context)
{
    ServiceEvent *event = (ServiceEvent *)context;
    HANDLE source = RegisterEventSourceW(NULL, L"Service Control Manager");
    DWORD error = ERROR_SUCCESS;
    if (!source)
        error = GetLastError();
    else {
        if (!ReportEventW(source, event->format->type, 0, event->format->id, event->user,
                          event->count, 0, event->strings, NULL))
            error = GetLastError();
        DeregisterEventSource(source);
    }
    if (error)
        ScTrace("[services] Event %08lx failed err=%lu\n", event->format->id, error);
    LocalFree(event);
    return error;
}

BOOL WINAPI NCFireEvent(DWORD index, ...)
{
    // EventLog closes its RPC interface before reporting SERVICE_STOPPED.
    if (ScShutdownInProgress || index >= NCE_InvalidIndex)
        return FALSE;

    const EventFormat *format = &formats[index];
    LPCWSTR strings[5];
    WCHAR numeric[5][32];
    DWORD sizes[5], bytes = 0;
    va_list args;
    va_start(args, index);
    WORD count = 0;
    for (const char *field = format->fields; *field; ++field, ++count) {
        if (*field == 's') {
            strings[count] = va_arg(args, LPCWSTR);
            if (!strings[count])
                strings[count] = L"";
        } else {
            DWORD value = va_arg(args, DWORD);
            const WCHAR *pattern = *field == 'e' ? L"%%%%%lu" :
                                   *field == 'x' ? L"%lu (0x%lX)" : L"%lu";
            _snwprintf(numeric[count], 32, pattern, value, value);
            strings[count] = numeric[count];
        }
        sizes[count] = (lstrlenW(strings[count]) + 1) * sizeof(WCHAR);
        if (sizes[count] > 32000 - bytes) {
            va_end(args);
            return FALSE;
        }
        bytes += sizes[count];
    }
    PSID user = index == NEVENT_SERVICE_CONTROL_SUCCESS ? va_arg(args, PSID) : NULL;
    va_end(args);

    ServiceEvent *event = (ServiceEvent *)LocalAlloc(LPTR, sizeof(ServiceEvent) + bytes);
    if (!event)
        return FALSE;
    event->format = format;
    event->count = count;
    if (user && CopySid(sizeof(event->sid), event->sid, user))
        event->user = event->sid;
    BYTE *out = (BYTE *)(event + 1);
    for (WORD i = 0; i < count; ++i) {
        CopyMemory(out, strings[i], sizes[i]);
        event->strings[i] = (LPCWSTR)out;
        out += sizes[i];
    }
    if (QueueUserWorkItem(WriteEvent, event, WT_EXECUTEDEFAULT))
        return TRUE;
    LocalFree(event);
    return FALSE;
}

/* DbgPrint is filtered on a free build. Use PowerXP's serial console. */
void ScTrace(const char *format, ...)
{
    char bytes[256];
    WCHAR buffer[256];
    UNICODE_STRING message;
    va_list args;
    va_start(args, format);
    int n = _vsnprintf(bytes, sizeof(bytes) - 1, format, args);
    va_end(args);
    if (n < 0 || n >= sizeof(bytes)) n = sizeof(bytes) - 1;
    for (int i = 0; i < n; ++i) buffer[i] = (UCHAR)bytes[i];
    buffer[n] = 0;
    RtlInitUnicodeString(&message, buffer);
    NtDisplayString(&message);
}
