#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/decision_tree.h"

/**************** NODE CREATION ****************/

DecisionNode* createDecisionNode(const char* condition) {
    DecisionNode* node = (DecisionNode*)malloc(sizeof(DecisionNode));
    if (!node) return NULL;

    node->type = DECISION_NODE;
    node->data = strdup(condition);
    node->yes_branch = NULL;
    node->no_branch = NULL;

    return node;
}

DecisionNode* createActionNode(const char* action) {
    DecisionNode* node = (DecisionNode*)malloc(sizeof(DecisionNode));
    if (!node) return NULL;

    node->type = ACTION_NODE;
    node->data = strdup(action);
    node->yes_branch = NULL;
    node->no_branch = NULL;

    return node;
}

/**************** LINKING ****************/

int attachBranches(DecisionNode* parent,
                   DecisionNode* yes_child,
                   DecisionNode* no_child) {
    if (!parent || parent->type != DECISION_NODE)
        return -1;

    parent->yes_branch = yes_child;
    parent->no_branch = no_child;
    return 0;
}

/**************** UTILITIES ****************/

void printTree(DecisionNode* node, int depth) {
    if (!node) return;

    for (int i = 0; i < depth; i++) printf("  ");

    if (node->type == DECISION_NODE) {
        printf("[DECISION] %s\n", node->data);
        printTree(node->yes_branch, depth + 1);
        printTree(node->no_branch, depth + 1);
    } else {
        printf("[ACTION] %s\n", node->data);
    }
}

int getTreeHeight(DecisionNode* node) {
    if (!node) return 0;

    int h1 = getTreeHeight(node->yes_branch);
    int h2 = getTreeHeight(node->no_branch);

    return 1 + (h1 > h2 ? h1 : h2);
}

/**************** QUERY ****************/

NodeType getNodeType(DecisionNode* node) { return node->type; }
const char* getNodeData(DecisionNode* node) { return node->data; }
DecisionNode* getYesBranch(DecisionNode* node) { return node->yes_branch; }
DecisionNode* getNoBranch(DecisionNode* node) { return node->no_branch; }

/**************** MEMORY ****************/

void destroyTree(DecisionNode* root) {
    if (!root) return;

    destroyTree(root->yes_branch);
    destroyTree(root->no_branch);

    free(root->data);
    free(root);
}

/**************** SAMPLE TREE FOR MEMBER B ****************/

DecisionNode* buildSampleGameTree() {
    DecisionNode* attack = createActionNode("ATTACK");
    DecisionNode* defend = createActionNode("DEFEND");
    DecisionNode* flee   = createActionNode("FLEE");
    DecisionNode* patrol = createActionNode("PATROL");

    DecisionNode* healthCheck     = createDecisionNode("Is health > 50%");
    DecisionNode* enemyNearCheck  = createDecisionNode("Is enemy near?");
    DecisionNode* ammoCheck       = createDecisionNode("Has ammo?");

    attachBranches(ammoCheck, attack, patrol);
    attachBranches(enemyNearCheck, ammoCheck, defend);
    attachBranches(healthCheck, enemyNearCheck, flee);

    return healthCheck;
}
