#include <stdio.h>
#include <string.h>

void countFrequency(const char *str, const char *filename) {
    int counts[36] = {0}; 
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c >= '0' && c <= '9') {
            counts[c - '0']++;
        } else if (c >= 'A' && c <= 'Z') {
            counts[c - 'A' + 10]++;
        }
    }

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法打开文件！\n");
        return;
    }

    for (i = 0; i < 36; i++) {
        if (counts[i] > 0) {
            if (i < 10) {
                fprintf(fp, "字符 '%c' 出现了 %d 次\n", '0' + i, counts[i]);
            } else {
                fprintf(fp, "字符 '%c' 出现了 %d 次\n", 'A' + (i - 10), counts[i]);
            }
        }
    }
    
    fclose(fp);
    printf("统计完成，已成功保存到文件: %s\n", filename);
}

int main() {
    char inputStr[100];
    
    printf("请输入字符串(仅支持A-Z和0-9): ");
    scanf("%s", inputStr);
    
    countFrequency(inputStr, "result.txt");
    
    return 0;
}