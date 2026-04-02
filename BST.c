/*-----------
BST.c
a program to implement binary search tree

RISHAA
Jan 21st 2026
-------------*/
#include <stdio.h>
#include <stdlib.h>

//tree structure
typedef struct TreeType {
    int Data;
    struct TreeType* Left;
    struct TreeType* Right;
} TREENODE;

TREENODE *Root;

void InitTree();
void InsertTreeNode(int Num);
void Inorder(TREENODE *Root);
void Preorder(TREENODE *Root);
void Postorder(TREENODE *Root);
void DisplayLeafNodes(TREENODE *Root);
void SearchNode(TREENODE *Root, int Num);
int CheckleafNode(int Num);

//main function
int main() {
    int Num, choice;
    printf("Binary Search Tree Implementation\n");
    InitTree();

    while (1) {
        printf("\n---Menu---\n");
        printf("1. Insert Node\n");
        printf("2. Inorder Traversal\n");
        printf("3. Preorder Traversal\n");
        printf("4. Postorder Traversal\n");
        printf("5.Display Leaf Nodes\n");
        printf("6.Search Node\n");
        printf("7. Check if a node is a leaf node\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number to insert: ");
                scanf("%d", &Num);
                InsertTreeNode(Num);
                break;
            case 2:
                printf("Inorder Traversal: ");
                Inorder(Root);
                printf("\n");
                break;
            case 3:
                printf("Preorder Traversal: ");
                Preorder(Root);
                printf("\n");
                break;
            case 4:
                printf("Postorder Traversal: ");
                Postorder(Root);
                printf("\n");
                break;
            case 5:
                printf("Leaf Nodes: ");
                DisplayLeafNodes(Root);
                printf("\n");
                break;
            case 6:
                printf("Enter number to search: "); 
                scanf("%d", &Num);
                SearchNode(Root, Num);
                break;
            case 7:
                printf("Enter number to check if it's a leaf node: ");
                scanf("%d", &Num);
                if (CheckleafNode(Num)) {
                    printf("Node %d is a leaf node.\n", Num);
                } else {
                    printf("Node %d is not a leaf node.\n", Num);
                }
            case 8:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

//initialize tree
void InitTree() {
    Root = NULL;
}

//insert node into tree
void InsertTreeNode(int Num) {
    TREENODE *Node, *Curr, *Prev;

    Node = (TREENODE *)malloc(sizeof(TREENODE));
    Node->Data = Num;
    Node->Left = NULL;
    Node->Right = NULL;

    //case 1: tree is empty
    if (Root == NULL) {
        Root = Node;
        return;
    }

    //case 2: tree is not empty
    Curr = Root;
    while (Curr != NULL) {
        if (Num < Curr->Data) {
            Prev = Curr;
            Curr = Curr->Left;
        } else {
            Prev = Curr;
            Curr = Curr->Right;
        }
    }

    if (Num < Prev->Data) {
        Prev->Left = Node;
    } else {
        Prev->Right = Node;
    }
}

//inorder traversal
void Inorder(TREENODE *Root) {
    if (Root) {
        Inorder(Root->Left);
        printf("%d ", Root->Data);
        Inorder(Root->Right);
    }
}

//preorder traversal
void Preorder(TREENODE *Root) {
    if (Root) {
        printf("%d ", Root->Data);
        Preorder(Root->Left);
        Preorder(Root->Right);
    }
}

//postorder traversal
void Postorder(TREENODE *Root) {
    if (Root) {
        Postorder(Root->Left);
        Postorder(Root->Right);
        printf("%d ", Root->Data);
    }
}

//display leaf nodes
void DisplayLeafNodes(TREENODE *Root) {
    if (Root) {
        if (Root->Left == NULL && Root->Right == NULL) {
            printf("%d ", Root->Data);
        }
        DisplayLeafNodes(Root->Left);
        DisplayLeafNodes(Root->Right);
    }
}

//search for a node
void SearchNode(TREENODE *Root, int Num) {
    if (Root == NULL) {
        printf("Node %d not found in the tree.\n", Num);
        return;
    }
    if (Root->Data == Num) {
        printf("Node %d found in the tree.\n", Num);
        return;
    }
    if (Num < Root->Data) {
        SearchNode(Root->Left, Num);
    } else {
        SearchNode(Root->Right, Num);
    }
}

//check if a node is a leaf node
int CheckleafNode(int Num) {
    TREENODE *Curr = Root;
    while (Curr != NULL) {
        if (Curr->Data == Num) {
            return (Curr->Left == NULL && Curr->Right == NULL);
        }
        if (Num < Curr->Data) {
            Curr = Curr->Left;
        } else {
            Curr = Curr->Right;
        }
    }
    return 0; // Node not found, so it's not a leaf node
}