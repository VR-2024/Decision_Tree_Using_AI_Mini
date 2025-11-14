#include <stdio.h>
#include "../include/evaluator.h"

// Ask user yes/no branch
DecisionNode* evaluateNode(DecisionNode* node) {
    if (!node) return NULL;

    if (node->type == ACTION_NODE) {
        printf("AI Action → %s\n", node->data);
        return NULL;
    }

    char choice;

    printf("\nCondition: %s ? (y/n): ", node->data);
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y')
        return node->yes_branch;
    else
        return node->no_branch;
}

// Run interactive simulation
void runInteractiveAI(DecisionNode* root) {
    DecisionNode* current = root;

    printf("\n====== INTERACTIVE AI ENGINE ======\n");

    while (current && current->type != ACTION_NODE) {
        current = evaluateNode(current);
    }

    if (current)
        printf("Final Action: %s\n", current->data);

    printf("==================================\n");
}

// Run automatic demo
void runDemoSimulation(DecisionNode* root) {
    printf("\n====== AUTO DEMO TREE PRINT ======\n");
    printTree(root, 0);
    printf("Tree height: %d\n", getTreeHeight(root));
    printf("=================================\n");
}
