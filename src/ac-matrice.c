#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

#define ALPHABET_SIZE 256

typedef struct {
    int maxNode, nextNode;
    int **trans;
    int *supply;
    int *wordCount;
} *Trie;


Trie createTrie(int maxNode) {
    Trie t = malloc(sizeof(*t));
    if (!t) { perror("malloc trie"); exit(1); }
    
    t->maxNode = maxNode;
    t->nextNode = 1;
    
    int *mem = malloc(maxNode * ALPHABET_SIZE * sizeof(int));
    if (!mem) { perror("malloc matrix"); exit(1); }
    
    t->trans = malloc(maxNode * sizeof(int*));
    if (!t->trans) { perror("malloc trans"); exit(1); }
    
    for (int i = 0; i < maxNode; i++) {
        t->trans[i] = mem + i * ALPHABET_SIZE;
        for (int j = 0; j < ALPHABET_SIZE; j++) 
            t->trans[i][j] = -1;
    }
    
    t->supply = calloc(maxNode, sizeof(int));
    if (!t->supply) { perror("calloc supply"); exit(1); }
    
    t->wordCount = calloc(maxNode, sizeof(int));
    if (!t->wordCount) { perror("calloc wordCount"); exit(1); }
    
    return t;
}

void freeTrie(Trie t) {
    if (!t) return;
    if (t->trans) {
        free(t->trans[0]);
        free(t->trans);
    }
    free(t->supply);
    free(t->wordCount);
    free(t);
}

void insertInTrie(Trie t, unsigned char *w) {
    int state = 0;
    for (; *w; w++) {
        if (t->trans[state][*w] == -1) {
            if (t->nextNode >= t->maxNode) {
                fprintf(stderr, "Error: Trie overflow (maxNode=%d)\n", t->maxNode);
                exit(1);
            }
            t->trans[state][*w] = t->nextNode++;
        }
        state = t->trans[state][*w];
    }
    t->wordCount[state]++;
}

void computeSupplyLinks(Trie t) {
    Queue q = createQueue(t->nextNode);
    
    for (int c = 0; c < ALPHABET_SIZE; c++) {
        if (t->trans[0][c] != -1) {
            Enfiler(q, t->trans[0][c]);
            t->supply[t->trans[0][c]] = 0;
        }
    }
    
    while (!isEmptyQueue(q)) {
        int state = Defiler(q);
        
        for (int c = 0; c < ALPHABET_SIZE; c++) {
            int child = t->trans[state][c];
            if (child == -1) continue;
            
            Enfiler(q, child);
            
            int sup = t->supply[state];
            while (sup != 0 && t->trans[sup][c] == -1)
                sup = t->supply[sup];
            
            t->supply[child] = (t->trans[sup][c] != -1 && t->trans[sup][c] != child) 
                               ? t->trans[sup][c] : 0;
            
            t->wordCount[child] += t->wordCount[t->supply[child]];
        }
    }

    freeQueue(q);
}

int searchAhoCorasick(Trie t, unsigned char *text) {
    int count = 0, state = 0;
    
    for (; *text; text++) {
        unsigned char c = *text;
        while (state != 0 && t->trans[state][c] == -1)
            state = t->supply[state];
        
        if (t->trans[state][c] != -1)
            state = t->trans[state][c];
        
        count += t->wordCount[state];
    }
    
    return count;
}

char* readFile(const char *filename, long *size) {
    FILE *f = fopen(filename, "rb");
    if (!f) { perror(filename); exit(1); }
    
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    char *buffer = malloc(*size + 1);
    if (!buffer) { perror("malloc read"); exit(1); }
    
    size_t read = fread(buffer, 1, *size, f);
    if (read != (size_t)*size) {
        fprintf(stderr, "Error reading %s\n", filename);
        exit(1);
    }
    
    buffer[*size] = '\0';
    fclose(f);
    
    return buffer;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <words_file> <text_file>\n", argv[0]);
        return 1;
    }
    
    long wordsSize;
    char *wordsContent = readFile(argv[1], &wordsSize);
    
    int wordCount = 0;
    for (long i = 0; i < wordsSize; i++)
        if (wordsContent[i] == '\n') wordCount++;
    
    Trie trie = createTrie(wordCount * 50);
    
    char *line = strtok(wordsContent, "\n\r");
    while (line) {
        if (*line) insertInTrie(trie, (unsigned char*)line);
        line = strtok(NULL, "\n\r");
    }
    free(wordsContent);
    
    computeSupplyLinks(trie);
    
    long textSize;
    char *text = readFile(argv[2], &textSize);
    
    int occurrences = searchAhoCorasick(trie, (unsigned char*)text);
    
    printf("%d\n", occurrences);
    
    free(text);
    freeTrie(trie);
    
    return 0;
}