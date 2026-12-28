#include <crypto/rc4.h>

void rc4_key(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pbKey) {
	unsigned int i;
	unsigned char j = 0;
	for (i = 0; i < 256; i++) {
		pKS->S[i] = (unsigned char)i;
	}
	if (dwLen == 0) {
		pKS->i = 0;
		pKS->j = 0;
		return;
	}
	for (i = 0; i < 256; i++) {
		unsigned char tmp;
		j = (unsigned char)(j + pKS->S[i] + pbKey[i % dwLen]);
		tmp = pKS->S[i];
		pKS->S[i] = pKS->S[j];
		pKS->S[j] = tmp;
	}
	pKS->i = 0;
	pKS->j = 0;
}

void rc4(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pBuf) {
	unsigned int k;
	unsigned char i = pKS->i;
	unsigned char j = pKS->j;
	for (k = 0; k < dwLen; k++) {
		unsigned char tmp;
		i = (unsigned char)(i + 1);
		j = (unsigned char)(j + pKS->S[i]);
		tmp = pKS->S[i];
		pKS->S[i] = pKS->S[j];
		pKS->S[j] = tmp;
		pBuf[k] ^= pKS->S[(unsigned char)(pKS->S[i] + pKS->S[j])];
	}
	pKS->i = i;
	pKS->j = j;
}
