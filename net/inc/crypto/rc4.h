#pragma once

typedef struct RC4_KEYSTRUCT {
	unsigned char S[256];
	unsigned char i;
	unsigned char j;
} RC4_KEYSTRUCT;

void rc4_key(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pbKey);
void rc4(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pBuf);
