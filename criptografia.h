#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void gerar_salt(char* outHex, size_t outSize);
void hash_senha(const char* senha, const char* saltHex, char* outHex, size_t outSize);
void criptografar(char* texto);
void descriptografar(char* texto);

#ifdef __cplusplus
}
#endif
