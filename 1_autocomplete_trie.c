// 1_autocomplete_trie.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET 26
#define TOP_K 5

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET];
    int isEnd;
    int frequency;
} TrieNode;

TrieNode* createNode() {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    node->isEnd = 0;
    node->frequency = 0;
    for (int i = 0; i < ALPHABET; i++)
        node->children[i] = NULL;
    return node;
}

void insert(TrieNode* root, char* word) {
    TrieNode* curr = root;
    for (int i = 0; word[i]; i++) {
        int index = word[i] - 'a';
        if (!curr->children[index])
            curr->children[index] = createNode();
        curr = curr->children[index];
    }
    curr->isEnd = 1;
    curr->frequency++;
}

void dfs(TrieNode* root, char* buffer, int depth) {
    if (root->isEnd) {
        buffer[depth] = '\0';
        printf("%s (freq: %d)\n", buffer, root->frequency);
    }
    for (int i = 0; i < ALPHABET; i++) {
        if (root->children[i]) {
            buffer[depth] = i + 'a';
            dfs(root->children[i], buffer, depth + 1);
        }
    }
}

void autocomplete(TrieNode* root, char* prefix) {
    TrieNode* curr = root;
    for (int i = 0; prefix[i]; i++) {
        int index = prefix[i] - 'a';
        if (!curr->children[index]) {
            printf("No suggestions\n");
            return;
        }
        curr = curr->children[index];
    }

    char buffer[100];
    strcpy(buffer, prefix);
    dfs(curr, buffer, strlen(prefix));
}

int main() {
    TrieNode* root = createNode();

    insert(root, "apple");
    insert(root, "app");
    insert(root, "april");
    insert(root, "app");

    autocomplete(root, "ap");
    return 0;
}