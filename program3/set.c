#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 128
#define TMP_FILE_CNT 16

// 比较函数
int cmp(const void *a, const void *b)
{
    return *(int*)a - *(int*)b;
}

// 生成随机文件
int generate_random_file(const char *filename, int total_num)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) return 0;
    srand((unsigned)time(NULL));
    for(int i=0;i<total_num;i++)
    {
        int val = rand();
        fwrite(&val, sizeof(int), 1, fp);
    }
    fclose(fp);
    return 1;
}

// 分块、内部排序
int split_and_sort(const char *infile, char tmp_files[][32])
{
    FILE *fin = fopen(infile, "rb");
    if (!fin) return -1;
    int buf[BLOCK_SIZE];
    int file_idx = 0;
    int read_cnt;
    while((read_cnt = fread(buf, sizeof(int), BLOCK_SIZE, fin)) > 0)
    {
        qsort(buf, read_cnt, sizeof(int), cmp);
        sprintf(tmp_files[file_idx], "tmp_%d.dat", file_idx);
        FILE *fout = fopen(tmp_files[file_idx], "wb");
        fwrite(buf, sizeof(int), read_cnt, fout);
        fclose(fout);
        file_idx++;
    }
    fclose(fin);
    return file_idx;
}

// 二路归并两个有序文件
void merge_two_file(const char *f1, const char *f2, const char *out)
{
    FILE *fp1 = fopen(f1, "rb");
    FILE *fp2 = fopen(f2, "rb");
    FILE *fpout = fopen(out, "wb");
    if(!fp1 || !fp2 || !fpout) return;
    int a, b;
    int has_a = fread(&a, sizeof(int), 1, fp1);
    int has_b = fread(&b, sizeof(int), 1, fp2);
    while(has_a && has_b)
    {
        if(a < b)
        {
            fwrite(&a, sizeof(int),1,fpout);
            has_a = fread(&a, sizeof(int),1,fp1);
        }
        else
        {
            fwrite(&b, sizeof(int),1,fpout);
            has_b = fread(&b, sizeof(int),1,fp2);
        }
    }
    while(has_a)
    {
        fwrite(&a, sizeof(int),1,fpout);
        has_a = fread(&a, sizeof(int),1,fp1);
    }
    while(has_b)
    {
        fwrite(&b, sizeof(int),1,fpout);
        has_b = fread(&b, sizeof(int),1,fp2);
    }
    fclose(fp1);
    fclose(fp2);
    fclose(fpout);
    remove(f1);
    remove(f2);
}

// 递归归并全部临时文件
void merge_all(char tmp_files[][32], int file_num, const char *result_file)
{
    if(file_num == 1)
    {
        rename(tmp_files[0], result_file);
        return;
    }
    char new_tmp[TMP_FILE_CNT][32];
    int new_cnt = 0;
    int i=0;
    for(i=0;i<file_num-1;i+=2)
    {
        sprintf(new_tmp[new_cnt], "m_%d.dat", new_cnt);
        merge_two_file(tmp_files[i], tmp_files[i+1], new_tmp[new_cnt]);
        new_cnt++;
    }
    if(file_num % 2 == 1)
    {
        sprintf(new_tmp[new_cnt], "m_%d.dat", new_cnt);
        rename(tmp_files[i], new_tmp[new_cnt]);
        new_cnt++;
    }
    merge_all(new_tmp, new_cnt, result_file);
}

// 打印文件内容
void show_file(const char *filename, int limit)
{
    FILE *fp = fopen(filename, "rb");
    if(!fp) return;
    int x, cnt=0;
    printf("[");
    while(fread(&x, sizeof(int),1,fp) && cnt < limit)
    {
        printf("%d ", x);
        cnt++;
    }
    printf("]\n");
    fclose(fp);
}

int main()
{
    const char *input = "input.dat";
    const char *output = "sorted_result.dat";
    char tmp_files[TMP_FILE_CNT][32];
    int total = 200;
    printf("生成随机整数文件，共 %d 个整数\n", total);
    generate_random_file(input, total);
    printf("原始文件前15个：");
    show_file(input,15);
    int block_num = split_and_sort(input, tmp_files);
    printf("分块完成，一共 %d 个有序块\n", block_num);
    merge_all(tmp_files, block_num, output);
    printf("外部排序完成，结果文件前15个：");
    show_file(output,15);
    remove(input);
    return 0;
}