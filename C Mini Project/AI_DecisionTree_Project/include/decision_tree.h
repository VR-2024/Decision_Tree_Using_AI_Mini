#ifndef DECISION_TREE_H
#define DECISION_TREE_H

typedef enum {
    DECISION_NODE,
    ACTION_NODE
} NodeType;

typedef struct DecisionNode {
    NodeType type;
    char* data;
    struct DecisionNode* yes_branch;
    struct DecisionNode* no_branch;
} DecisionNode;

// Node creation
DecisionNode* createDecisionNode(const char* condition);
DecisionNode* createActionNode(const char* action);

// Linking
int attachBranches(DecisionNode* parent,
                   DecisionNode* yes_child,
                   DecisionNode* no_child);

// Tree utilities
void printTree(DecisionNode* node, int depth);
int getTreeHeight(DecisionNode* node);

// Querying
NodeType getNodeType(DecisionNode* node);
const char* getNodeData(DecisionNode* node);
DecisionNode* getYesBranch(DecisionNode* node);
DecisionNode* getNoBranch(DecisionNode* node);

// Memory cleanup
void destroyTree(DecisionNode* root);

// Build sample AI tree (used by Member B)
DecisionNode* buildSampleGameTree();

#endif
