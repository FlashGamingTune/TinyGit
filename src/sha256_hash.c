#include "sha256_hash.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <openssl/sha.h>

int sha256_hash(const char *filename, char *output){
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    printf("ERROR: Could not able to open File : %s", filename);
    return 0;
  }

  SHA256_CTX sha_context;
  SHA256_Init(&sha_context);

  unsigned char buffer[32768];
  size_t bytes_read = 0;

  while ((bytes_read = fread(buffer, 1, sizeof(buffer), file))){
    SHA256_Update(&sha_context, buffer, bytes_read);
  }

  fclose(file);
  unsigned char raw_hash[SHA256_DIGEST_LENGTH];
  SHA256_Final(raw_hash, &sha_context);

  for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
    sprintf(output + (i * 2), "%02x", raw_hash[i]);
  }

  output[SHA256_DIGEST_LENGTH * 2] = '\0';

  return 1;
}

