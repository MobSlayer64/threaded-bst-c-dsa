#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


struct tbtNode {
    int val;
    int rbit;
    int lbit;
    struct tbtNode *right;
    struct tbtNode*left;
};

void create(struct tbtNode *head) {
    struct tbtNode *root, *temp, *curr;
    char ch;

    root = (struct tbtNode*)malloc(sizeof(struct tbtNode));
    printf("Enter root data: ");
    scanf("%d", &root->val);

    root->left = head;
    root->right = head;
    root->lbit = 0;
    root->rbit = 0;

    head->left = root;
    head->right = head;
    head->lbit = 1;
    head->rbit = 1;

    do {
        bool flag = true;
        temp = root;
        curr = (struct tbtNode*)malloc(sizeof(struct tbtNode));

        printf("Enter data: ");
        scanf("%d", &curr->val);
        curr->lbit = 0;
        curr->rbit = 0;

        while(flag) {
            printf("Enter choice l/r: ");
            scanf(" %c", &ch);
            if (ch == 'l') {
                if (temp->lbit == 0) {
                    curr->right = temp;
                    curr->left = temp->left;
                    temp->left = curr;
                    temp->lbit = 1;
                    flag = false;
                } 
                else{
                    temp = temp->left;
                }
            }
            else {
                if (temp->rbit == 0) {
                    curr->left = temp;
                    curr->right = temp->right;
                    temp->right = curr;
                    temp->rbit = 1;
                    flag = false;
                }
                else {
                    temp = temp->right;
                }
            }
        }

        printf("Do you want to add more nodes (y/n)?: ");
        scanf(" %c", &ch);
    } while (ch == 'y');
}

struct tbtNode* inordersucc(struct tbtNode *temp){
    struct tbtNode *x = temp->right;
    if (temp->rbit == 1){
        while(x->lbit == 1){
            x = x->left;
        }
    }

    return x;
}

void inorder(struct tbtNode *head) {
    struct tbtNode *temp = head;  
    while(true){
        temp = inordersucc(temp);
        if (temp == head){
            break;
        }
        printf("%d ", temp->val);
    }
    printf("\n");
}

void preorder(struct tbtNode *head) {
    struct tbtNode *temp;
    temp = head->left;
    while (temp != head) {
        printf("%d ", temp->val);
        while (temp->lbit != 0) {
            temp = temp->left;
            printf("%d ", temp->val);
        }
        while (temp->rbit == 0){
            temp = temp->right;
        }
        temp = temp->right;
    }
    printf("\n");
}
   
int main() {
    struct tbtNode *head;
    head = (struct tbtNode*)malloc(sizeof(struct tbtNode));
    head->left = head;
    head->right = head;

    create(head);
    inorder(head);
    preorder(head);

    return 0;
}