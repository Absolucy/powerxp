/*
 * Small WinMM / macsnd diagnostic & playback utility for Windows XP SP1 PPC.
 *
 * Usage:
 *   sndtest                 - print audio status & play a short chord + Startup WAV
 *   sndtest <path.wav>      - play WAV via PlaySoundW
 *   sndtest tone            - play a 440/554/659 Hz PCM chord via waveOut
 *   sndtest auto|speaker|headphone - set macsnd output route
 *   sndtest vol <0-100>     - set master volume via WinMM mixer API
 */

#include <windows.h>
#include <mmsystem.h>
#include <winioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "macsnd_ioctl.h"

static void PrintStatus(void)
{
	UINT nWave = waveOutGetNumDevs();
	UINT nMix = mixerGetNumDevs();
	WAVEOUTCAPSW wc;
	HANDLE hDev;

	printf("WinMM: waveOutGetNumDevs=%u mixerGetNumDevs=%u\n", nWave, nMix);
	if (nWave > 0 && waveOutGetDevCapsW(0, &wc, sizeof(wc)) == MMSYSERR_NOERROR) {
		printf("  waveOut[0]: %ls (ch=%u fmt=0x%08lx sup=0x%08lx)\n",
			wc.szPname, (unsigned)wc.wChannels, (unsigned long)wc.dwFormats, (unsigned long)wc.dwSupport);
	}

	hDev = CreateFileW(MACSND_USER_PATH_W, GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
	if (hDev == INVALID_HANDLE_VALUE) {
		printf("macsnd: \\\\.\\MacSnd0 not present (err=%lu)\n", (unsigned long)GetLastError());
		return;
	}

	{
		MACSND_CAPS caps;
		MACSND_MIXER_STATE mx;
		ULONG route = 0;
		DWORD ret = 0;
		const char *routeName = "auto";

		ZeroMemory(&caps, sizeof(caps));
		if (DeviceIoControl(hDev, IOCTL_MACSND_GET_CAPS, NULL, 0, &caps, sizeof(caps), &ret, NULL)) {
			printf("macsnd: rev=%lu mfg=%lu screamer=%lu jack=%s\n",
				(unsigned long)caps.CodecRevision,
				(unsigned long)caps.CodecMfg,
				(unsigned long)caps.IsScreamer,
				caps.HeadphonePlugged ? "headphone/line-out" : "speaker");
		}
		if (DeviceIoControl(hDev, IOCTL_MACSND_GET_ROUTE, NULL, 0, &route, sizeof(route), &ret, NULL)) {
			if (route == MACSND_SPEAKER) routeName = "speaker";
			else if (route == MACSND_HEADPHONE) routeName = "headphone";
			printf("macsnd: route=%s (%lu)\n", routeName, (unsigned long)route);
		}
		ZeroMemory(&mx, sizeof(mx));
		if (DeviceIoControl(hDev, IOCTL_MACSND_GET_MIXER, NULL, 0, &mx, sizeof(mx), &ret, NULL)) {
			printf("macsnd: master=%lu/%lu mute=%lu wave=%lu/%lu mute=%lu\n",
				(unsigned long)mx.MasterVolLeft, (unsigned long)mx.MasterVolRight,
				(unsigned long)mx.MasterMute,
				(unsigned long)mx.WaveVolLeft, (unsigned long)mx.WaveVolRight,
				(unsigned long)mx.WaveMute);
		}
	}
	CloseHandle(hDev);
}

static int PlayTone(void)
{
	const unsigned rate = 44100;
	const unsigned frames = rate / 2; /* 0.5 s */
	short *pcm;
	WAVEFORMATEX wfx;
	HWAVEOUT hwo = NULL;
	WAVEHDR hdr;
	HANDLE hEvt;
	MMRESULT mmr;
	unsigned i;

	pcm = (short *)HeapAlloc(GetProcessHeap(), 0, frames * 2 * sizeof(short));
	if (!pcm) return 1;

	/* Gentle A-major chord (440 + 554.37 + 659.25 Hz) with fade-in/out */
	for (i = 0; i < frames; i++) {
		double t = (double)i / (double)rate;
		double env = 1.0;
		double s;
		short v;
		if (i < 1000) env = (double)i / 1000.0;
		else if (i > frames - 4000) env = (double)(frames - i) / 4000.0;
		s = (sin(2.0 * 3.14159265358979 * 440.0 * t)
		   + sin(2.0 * 3.14159265358979 * 554.37 * t)
		   + sin(2.0 * 3.14159265358979 * 659.25 * t)) * (9000.0 * env / 3.0);
		v = (short)s;
		pcm[i * 2] = v;
		pcm[i * 2 + 1] = v;
	}

	ZeroMemory(&wfx, sizeof(wfx));
	wfx.wFormatTag = WAVE_FORMAT_PCM;
	wfx.nChannels = 2;
	wfx.nSamplesPerSec = rate;
	wfx.wBitsPerSample = 16;
	wfx.nBlockAlign = 4;
	wfx.nAvgBytesPerSec = rate * 4;

	hEvt = CreateEventW(NULL, FALSE, FALSE, NULL);
	mmr = waveOutOpen(&hwo, WAVE_MAPPER, &wfx, (DWORD_PTR)hEvt, 0, CALLBACK_EVENT);
	if (mmr != MMSYSERR_NOERROR) {
		printf("waveOutOpen failed: %u\n", (unsigned)mmr);
		CloseHandle(hEvt);
		HeapFree(GetProcessHeap(), 0, pcm);
		return 1;
	}

	ZeroMemory(&hdr, sizeof(hdr));
	hdr.lpData = (LPSTR)pcm;
	hdr.dwBufferLength = frames * 4;
	waveOutPrepareHeader(hwo, &hdr, sizeof(hdr));
	ResetEvent(hEvt);
	mmr = waveOutWrite(hwo, &hdr, sizeof(hdr));
	if (mmr == MMSYSERR_NOERROR) {
		while ((hdr.dwFlags & WHDR_DONE) == 0) {
			if (WaitForSingleObject(hEvt, 3000) == WAIT_TIMEOUT) {
				printf("waveOutWrite timed out\n");
				break;
			}
		}
	} else {
		printf("waveOutWrite failed: %u\n", (unsigned)mmr);
	}
	waveOutUnprepareHeader(hwo, &hdr, sizeof(hdr));
	waveOutClose(hwo);
	CloseHandle(hEvt);
	HeapFree(GetProcessHeap(), 0, pcm);
	printf("waveOut tone done (mmr=%u)\n", (unsigned)mmr);
	return mmr == MMSYSERR_NOERROR ? 0 : 1;
}

static int SetRoute(ULONG route)
{
	HANDLE hDev = CreateFileW(MACSND_USER_PATH_W, GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
	DWORD ret = 0;
	BOOL ok;
	if (hDev == INVALID_HANDLE_VALUE) {
		printf("cannot open \\\\.\\MacSnd0 (err=%lu)\n", (unsigned long)GetLastError());
		return 1;
	}
	ok = DeviceIoControl(hDev, IOCTL_MACSND_SET_ROUTE, &route, sizeof(route), NULL, 0, &ret, NULL);
	CloseHandle(hDev);
	printf("SET_ROUTE(%lu) -> %s\n", (unsigned long)route, ok ? "OK" : "FAIL");
	return ok ? 0 : 1;
}

static int SetMasterVol(int pct)
{
	HMIXER hmx = NULL;
	MIXERCONTROLDETAILS mcd;
	MIXERCONTROLDETAILS_UNSIGNED vals[2];
	MMRESULT mmr;
	DWORD v;

	if (pct < 0) pct = 0;
	if (pct > 100) pct = 100;
	v = (DWORD)((pct * 65535) / 100);

	mmr = mixerOpen(&hmx, 0, 0, 0, MIXER_OBJECTF_MIXER);
	if (mmr != MMSYSERR_NOERROR) {
		printf("mixerOpen failed: %u\n", (unsigned)mmr);
		return 1;
	}
	vals[0].dwValue = v;
	vals[1].dwValue = v;
	ZeroMemory(&mcd, sizeof(mcd));
	mcd.cbStruct = sizeof(mcd);
	mcd.dwControlID = 0; /* CTRL_ID_MASTER_VOL */
	mcd.cChannels = 2;
	mcd.cbDetails = sizeof(vals[0]);
	mcd.paDetails = vals;
	mmr = mixerSetControlDetails((HMIXEROBJ)hmx, &mcd, MIXER_SETCONTROLDETAILSF_VALUE);
	mixerClose(hmx);
	printf("master volume -> %d%% (%lu) mmr=%u\n", pct, (unsigned long)v, (unsigned)mmr);
	return mmr == MMSYSERR_NOERROR ? 0 : 1;
}

int __cdecl main(int argc, char **argv)
{
	PrintStatus();

	if (argc >= 2) {
		if (_stricmp(argv[1], "tone") == 0) {
			return PlayTone();
		}
		if (_stricmp(argv[1], "auto") == 0) {
			return SetRoute(MACSND_AUTO);
		}
		if (_stricmp(argv[1], "speaker") == 0) {
			return SetRoute(MACSND_SPEAKER);
		}
		if (_stricmp(argv[1], "headphone") == 0) {
			return SetRoute(MACSND_HEADPHONE);
		}
		if (_stricmp(argv[1], "vol") == 0 && argc >= 3) {
			return SetMasterVol(atoi(argv[2]));
		}
		{
			WCHAR wpath[MAX_PATH];
			BOOL ok;
			MultiByteToWideChar(CP_ACP, 0, argv[1], -1, wpath, MAX_PATH);
			printf("Playing %ls ...\n", wpath);
			ok = PlaySoundW(wpath, NULL, SND_FILENAME | SND_SYNC | SND_NODEFAULT);
			printf("PlaySoundW -> %d\n", (int)ok);
			return ok ? 0 : 1;
		}
	}

	if (waveOutGetNumDevs() == 0) {
		return 0;
	}
	PlayTone();
	printf("Playing Windows XP Startup.wav ...\n");
	{
		BOOL ok = PlaySoundW(L"C:\\WINDOWS\\Media\\Windows XP Startup.wav", NULL,
			SND_FILENAME | SND_SYNC | SND_NODEFAULT);
		printf("PlaySoundW(Startup) -> %d\n", (int)ok);
		return ok ? 0 : 1;
	}
}
