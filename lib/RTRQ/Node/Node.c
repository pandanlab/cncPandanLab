#include "Node.h"

Node createNode() {
    Node node;
    node.ptrData = NULL;
    node.sizeData = 0;
    node.indexFunc = 0;
    node.size_listFunc = 0;
    node.listFunc = NULL;
    node.statusNode = 0;
    return node;
}
