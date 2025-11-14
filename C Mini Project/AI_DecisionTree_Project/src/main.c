#include <stdio.h>
#include "../include/decision_tree.h"
#include "../include/evaluator.h"

int main() {

    // Build AI decision tree (from Member A)
    DecisionNode* root = buildSampleGameTree();

    int ch;
    printf("=== AI DECISION TREE PROJECT ===\n");
    printf("1. Show Tree Structure\n");
    printf("2. Run Interactive AI Simulation\n");
    printf("3. Exit\n");

    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1)
        runDemoSimulation(root);
    else if (ch == 2)
        runInteractiveAI(root);
    else
        printf("Exiting...\n");

    destroyTree(root);
    return 0;
}
