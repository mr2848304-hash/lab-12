#include<iostream>
using namespace std;

class BSTNode {
public:
    int isbn;
    string title;

    BSTNode* left;
    BSTNode* right;

    BSTNode(int i, string t) {
        isbn = i;
        title = t;
        left = NULL;
        right = NULL;
    }
};

class ListNode {
public:
    int isbn;
    string title;

    ListNode* next;

    ListNode(int i, string t) {
        isbn = i;
        title = t;
        next = NULL;
    }
};

BSTNode* insertBook(BSTNode* root, int isbn, string title) {

    if (root == NULL)
        return new BSTNode(isbn, title);

    if (isbn < root->isbn)
        root->left = insertBook(root->left, isbn, title);

    else if (isbn > root->isbn)
        root->right = insertBook(root->right, isbn, title);

    return root;
}

void inorder(BSTNode* root) {

    if (root == NULL)
        return;

    inorder(root->left);

    cout << root->isbn << " - " << root->title << endl;

    inorder(root->right);
}

void bstToLinkedList(BSTNode* root,
    ListNode*& head,
    ListNode*& tail) {

    if (root == NULL)
        return;

    bstToLinkedList(root->left, head, tail);

    ListNode* temp =
        new ListNode(root->isbn, root->title);

    if (head == NULL) {
        head = temp;
        tail = temp;
    }
    else {
        tail->next = temp;
        tail = temp;
    }

    bstToLinkedList(root->right, head, tail);
}

void displayList(ListNode* head) {

    while (head != NULL) {

        cout << head->isbn
            << " - "
            << head->title
            << endl;

        head = head->next;
    }
}

int main() {

    BSTNode* root = NULL;

    root = insertBook(root, 105, "DSA");
    root = insertBook(root, 102, "C++");
    root = insertBook(root, 120, "Database");
    root = insertBook(root, 101, "Programming");
    root = insertBook(root, 110, "Operating System");

    cout << "Books Stored in BST (Inorder):\n\n";

    inorder(root);

    ListNode* head = NULL;
    ListNode* tail = NULL;

    bstToLinkedList(root, head, tail);

    cout << "\n\nSorted Library Catalog:\n\n";

    displayList(head);

    return 0;
}