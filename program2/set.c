#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUF 1024
#define MAX_WORD 128

// 单词链表节点
typedef struct WordNode {
    char word[MAX_WORD];
    struct WordNode *next;
} WordNode;

// 排版参数
typedef struct {
    int indent;
    int page_lines;
    int page_width;
} FormatParam;

// 创建节点
WordNode* create_word(const char *s) {
    WordNode *p = (WordNode*)malloc(sizeof(WordNode));
    strcpy(p->word, s);
    p->next = NULL;
    return p;
}

// 释放链表
void free_word_list(WordNode *head) {
    WordNode *q;
    while (head) {
        q = head;
        head = head->next;
        free(q);
    }
}

// 预处理
void preprocess(char *src, char *dst) {
    int i = 0, j = 0;
    int last_space = 1;
    int last_blank = 0;
    while (src[i] != '\0') {
        if (src[i] == '\n') {
            if (src[i+1] == '\n') {
                if (!last_blank) {
                    dst[j++] = '\n';
                    dst[j++] = '\n';
                    last_blank = 1;
                }
                while (src[i+1] == '\n') i++;
                last_space = 1;
            } else {
                dst[j++] = '\n';
                last_space = 1;
                last_blank = 0;
            }
            i++;
        } else if (isspace(src[i])) {
            if (!last_space) {
                dst[j++] = ' ';
                last_space = 1;
            }
            i++;
        } else {
            dst[j++] = src[i];
            last_space = 0;
            last_blank = 0;
            i++;
        }
    }
    dst[j] = '\0';
}

// 分段
int split_paragraph(char *text, char para[][MAX_BUF], int max_para) {
    int cnt = 0;
    char *start = text;
    char *p = strstr(text, "\n\n");
    while (p != NULL && cnt < max_para) {
        int len = p - start;
        strncpy(para[cnt], start, len);
        para[cnt][len] = '\0';
        cnt++;
        start = p + 2;
        p = strstr(start, "\n\n");
    }
    if (cnt < max_para && strlen(start) > 0) {
        strcpy(para[cnt], start);
        cnt++;
    }
    return cnt;
}

// 拆单词
WordNode* split_words(char *s) {
    WordNode *head = NULL, *tail = NULL;
    char tmp[MAX_WORD];
    int idx = 0;
    while (*s != '\0') {
        if (isspace(*s)) {
            if (idx > 0) {
                tmp[idx] = '\0';
                WordNode *nw = create_word(tmp);
                if (!head) head = nw;
                else tail->next = nw;
                tail = nw;
                idx = 0;
            }
            s++;
        } else {
            tmp[idx++] = *s;
            s++;
        }
    }
    if (idx > 0) {
        tmp[idx] = '\0';
        WordNode *nw = create_word(tmp);
        if (!head) head = nw;
        else tail->next = nw;
        tail = nw;
    }
    return head;
}

// 段落排版
void format_paragraph(WordNode *words, FormatParam fp, int *line_cnt, int *page_no) {
    WordNode *p = words;
    int cur_len = fp.indent;
    for(int k=0;k<fp.indent;k++) putchar(' ');
    while (p != NULL) {
        int wlen = strlen(p->word);
        if (cur_len + (cur_len == fp.indent ? 0 : 1) + wlen > fp.page_width) {
            putchar('\n');
            (*line_cnt)++;
            if (*line_cnt >= fp.page_lines) {
                (*page_no)++;
                printf("\n===== Page %d =====\n", *page_no);
                *line_cnt = 0;
            }
            for(int k=0;k<fp.indent;k++) putchar(' ');
            cur_len = fp.indent;
        }
        if (cur_len != fp.indent) {
            putchar(' ');
            cur_len += 1;
        }
        printf("%s", p->word);
        cur_len += wlen;
        p = p->next;
    }
    putchar('\n');
    (*line_cnt)++;
    if (*line_cnt >= fp.page_lines) {
        (*page_no)++;
        printf("\n===== Page %d =====\n", *page_no);
        *line_cnt = 0;
    }
}

// 排版入口
void text_format(char *raw_text, FormatParam fp) {
    char proc_buf[MAX_BUF * 8];
    char para_buf[64][MAX_BUF];
    preprocess(raw_text, proc_buf);
    int para_num = split_paragraph(proc_buf, para_buf, 64);
    int line_count = 0;
    int page = 1;
    printf("===== Page %d =====\n", page);
    for (int i = 0; i < para_num; i++) {
        WordNode *wlist = split_words(para_buf[i]);
        format_paragraph(wlist, fp, &line_count, &page);
        free_word_list(wlist);
    }
}

int main() {
    FormatParam param = {4, 30, 80};
    char test_input[] = 
"Hello world. This is a text formatting demo.   Multiple spaces    will be compressed.\n\n"
"Data structure and C programming. The word cannot be split cross lines. "
"Pagination works when lines reach page limit.\n\n"
"Test another paragraph. One two three four five six seven eight nine ten. "
"ABCDEFGHIJKLMNOPQRSTUVWXYZ, test punctuation.";
    printf("【排版参数】缩进=%d, 页长=%d行, 页宽=%d字符\n\n", param.indent, param.page_lines, param.page_width);
    text_format(test_input, param);
    return 0;
}