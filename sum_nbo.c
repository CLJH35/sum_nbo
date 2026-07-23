#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>

uint32_t read_nbo(const char* filename) {
    // fopen 함수로 바이너리 값 읽어오기 rb
    FILE* fp = fopen(filename, "rb");
    // 파일이 없는 경우 예외처리
    if (fp == NULL) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    uint32_t net_val = 0;
    // fread 함수로 1바이트씩 4번 net_val에 값 넣어주기
    size_t read_bytes = fread(&net_val, 1, sizeof(uint32_t), fp);

    // 파일이 4바이트보다 작은 경우 예외처리
    if (read_bytes < sizeof(uint32_t)) {
        fprintf(stderr, "Error: Size of file %s is smaller than 4 bytes.\n", filename);
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    fclose(fp);

    // 파일(예: 네트워크 정보) -> 내 PC
    // 빅엔디안 -> 리틀 엔디안 형식 변환
    return ntohl(net_val);
}

int main(int argc, char* argv[]) {

    uint32_t sum = 0;

    // 합치는 파일 개수만큼 반복
    for (int i = 1; i < argc; i++) {
        uint32_t val = read_nbo(argv[i]);
        sum += val;
        
        // 10진수, 16진수 각각 출력
        printf("%u(0x%08x)", val, val);

        if (i < argc - 1) {
            printf(" + ");
        }
    }

    printf(" = %u(0x%08x)\n", sum, sum);

    return EXIT_SUCCESS;
}