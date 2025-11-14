#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static unsigned long long fnv1a64(const unsigned char* data, size_t len, unsigned long long seed)
{
    const unsigned long long FNV_OFFSET = 1469598103934665603ULL ^ seed;
    const unsigned long long FNV_PRIME  = 1099511628211ULL;
    unsigned long long hash = FNV_OFFSET;
    for (size_t i = 0; i < len; ++i) {
        hash ^= (unsigned long long)data[i];
        hash *= FNV_PRIME;
    }
    return hash;
}

static void to_hex64(unsigned long long v, char* out16)
{
    static const char* hex = "0123456789abcdef";
    for (int i = 15; i >= 0; --i) { out16[i] = hex[v & 0xF]; v >>= 4; }
}

void gerar_salt(char* outHex, size_t outSize)
{
    // 16 bytes em hex => 32 chars + '\0'
    if (outSize < 33) { if (outSize) outHex[0] = '\0'; return; }

    LARGE_INTEGER t; QueryPerformanceCounter(&t);
    srand((unsigned int)(GetTickCount() ^ (unsigned int)t.LowPart));

    unsigned char buf[16] = {0};
    for (int i = 0; i < 16; ++i) buf[i] = (unsigned char)(rand() & 0xFF);

    static const char* hex = "0123456789abcdef";
    for (int i = 0; i < 16; ++i) {
        outHex[i*2]   = hex[(buf[i] >> 4) & 0xF];
        outHex[i*2+1] = hex[buf[i] & 0xF];
    }
    outHex[32] = '\0';
}

void hash_senha(const char* senha, const char* saltHex, char* outHex, size_t outSize)
{
    if (outSize < 17) { if (outSize) outHex[0] = '\0'; return; }
    // seed derivado do saltHex (até 16 chars)
    unsigned long long seed = 0;
    for (int i = 0; saltHex && saltHex[i] && i < 16; ++i) {
        seed = (seed << 4) ^ (unsigned long long)saltHex[i];
    }
    unsigned long long h = fnv1a64((const unsigned char*)senha, strlen(senha), seed);
    char hex16[16];
    to_hex64(h, hex16);
    // copia como string
    size_t n = (outSize - 1) < 16 ? (outSize - 1) : 16;
    memcpy(outHex, hex16, n);
    outHex[n] = '\0';
}

void criptografar(char* texto) {
    for (int i = 0; i < strlen(texto); i++) {
        texto[i] ^= 0xAA; // XOR simples
    }
}

void descriptografar(char* texto) {
    criptografar(texto); // XOR reversível
}