#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

#define ALPHABET_SIZE 256

//nœud de la liste chaînée pour les transitions
typedef struct HashNode {
    unsigned char key;      // Caractère
    int value;              // État destination
    struct HashNode *next;  // Suivant dans la liste
} HashNode;

typedef struct {
    int maxNode, nextNode;
    HashNode **trans;       // trans[état] = liste chaînée des transitions
    int *supply;
    int *wordCount;
} *Trie;

// Récupérer une transition (retourne -1 si inexistante)
int getTransition(Trie t, int state, unsigned char c) {
    HashNode *node = t->trans[state];
    while (node) {
        if (node->key == c) return node->value;
        node = node->next;
    }
    return -1;
}

// Définir une transition
void setTransition(Trie t, int state, unsigned char c, int dest) {
    HashNode *node = malloc(sizeof(HashNode));
    if (!node) { perror("malloc hashnode"); exit(1); }
    
    node->key = c;
    node->value = dest;
    node->next = t->trans[state];  // Insertion en tête
    t->trans[state] = node;
}

// Libérer la liste chaînée d'un état
void freeHashList(HashNode *head) {
    while (head) {
        HashNode *temp = head;
        head = head->next;
        free(temp);
    }
}

Trie createTrie(int maxNode) {
    Trie t = malloc(sizeof(*t));
    if (!t) { perror("malloc trie"); exit(1); }
    
    t->maxNode = maxNode;
    t->nextNode = 1;
    
    // Allocation du tableau de listes chaînées
    t->trans = calloc(maxNode, sizeof(HashNode*));
    if (!t->trans) { perror("calloc trans"); exit(1); }
    
    t->supply = calloc(maxNode, sizeof(int));
    if (!t->supply) { perror("calloc supply"); exit(1); }
    
    t->wordCount = calloc(maxNode, sizeof(int));
    if (!t->wordCount) { perror("calloc wordCount"); exit(1); }
    
    return t;
}

void freeTrie(Trie t) {
    if (!t) return;
    
    if (t->trans) {
        for (int i = 0; i < t->nextNode; i++) {
            freeHashList(t->trans[i]);
        }
        free(t->trans);
    }
    
    free(t->supply);
    free(t->wordCount);
    free(t);
}

void insertInTrie(Trie t, unsigned char *w) {
    int state = 0;
    
    for (; *w; w++) {
        int next = getTransition(t, state, *w);
        
        if (next == -1) {
            if (t->nextNode >= t->maxNode) {
                fprintf(stderr, "Error: Trie overflow (maxNode=%d)\n", t->maxNode);
                exit(1);
            }
            next = t->nextNode++;
            setTransition(t, state, *w, next);
        }
        
        state = next;
    }
    
    t->wordCount[state]++;
}

void computeSupplyLinks(Trie t) {
    Queue q = createQueue(t->nextNode);
    
    //parcourir les transitions de la racine
    HashNode *node = t->trans[0];
    while (node) {
        Enfiler(q, node->value);
        t->supply[node->value] = 0;
        node = node->next;
    }
    
    // BFS
    while (!isEmptyQueue(q)) {
        int state = Defiler(q);
        
        // Parcourir toutes les transitions de cet état
        HashNode *child_node = t->trans[state];
        while (child_node) {
            unsigned char c = child_node->key;
            int child = child_node->value;
            
            Enfiler(q, child);
            
            // Calculer le suppléant
            int sup = t->supply[state];
            while (sup != 0 && getTransition(t, sup, c) == -1) {
                sup = t->supply[sup];
            }
            
            int sup_trans = getTransition(t, sup, c);
            t->supply[child] = (sup_trans != -1 && sup_trans != child) 
                               ? sup_trans : 0;
            
            // Propager les compteurs
            t->wordCount[child] += t->wordCount[t->supply[child]];
            
            child_node = child_node->next;
        }
    }
    
    freeQueue(q);
}

int searchAhoCorasick(Trie t, unsigned char *text) {
    int count = 0, state = 0;
    
    for (; *text; text++) {
        unsigned char c = *text;
        
        // Suivre les suppléants
        while (state != 0 && getTransition(t, state, c) == -1) {
            state = t->supply[state];
        }
        
        int next = getTransition(t, state, c);
        if (next != -1) {
            state = next;
        }
        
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