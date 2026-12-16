#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct node{
    int ID;
    char category[100],name[100];
    float price;
    struct node *left,*right;
}*NODE;

NODE create(int key,char name[],char cat[],float p){
    NODE n = (NODE)malloc(sizeof(struct node));
    n->ID = key;
    strcpy(n->name,name);
    strcpy(n->category,cat);
    n->price = p;
    n->left = NULL;
    n->right = NULL;
    return n;
}

NODE insert(NODE root,int key,char name[],char cat[],float p){
    if(root==NULL){return create(key,name,cat,p);}
    if(key < root->ID){root->left = insert(root->left,key,name,cat,p);}
    else if(key > root->ID){root->right = insert(root->right,key,name,cat,p);}
    else{printf("ID already exists.\n");}
    return root;
}

NODE search(NODE root, int key){
    if(root==NULL || root->ID == key){return root;}
    return key<root->ID ? search(root->left,key) : search(root->right,key);
}

NODE minPrice(NODE root) {
    if (!root) return NULL;
    NODE best = root, l = minPrice(root->left), r = minPrice(root->right);
    if (l && l->price < best->price) best = l;
    if (r && r->price < best->price) best = r;
    return best;
}

NODE maxPrice(NODE root) {
    if (!root) return NULL;
    NODE best = root, l = maxPrice(root->left), r = maxPrice(root->right);
    if (l && l->price > best->price) best = l;
    if (r && r->price > best->price) best = r;
    return best;
}

NODE minID(NODE root){
    while(root->left){root = root->left;}
    return root;
}

NODE deleteNode(NODE root,int key){
    if(!root){return NULL;}
    if(key<root->ID){root->left = deleteNode(root->left,key);}
    else if(key>root->ID){root->right = deleteNode(root->right,key);}
    else{
        if(!root->left){NODE temp = root->right; free(root); return temp;}
        if(!root->right){NODE temp = root->left; free(root); return temp;}

        NODE s = minID(root->right);
        root->ID = s->ID;
        strcpy(root->name,s->name);
        strcpy(root->category,s->category);
        root->price = s->price;
        root->right = deleteNode(root->right,s->ID);
    }
    return root;
}

void freeTree(NODE root){
    if(!root){return;}
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void display(NODE root){
    if(!root){return;}
    display(root->left);
    printf("%d\t%s\t%s\t\t%.2f\n",root->ID,root->name,root->category,root->price);
    display(root->right);
}

int main() {
    NODE root = NULL;
    int choice, id;
    char name[100], cat[100];
    float price;

    while (1) {
        printf("\n1. Insert product\n2. Search product\n3. Delete product\n"
               "4. View catalogue\n5. Min/Max price\n6. Exit\nEnter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("ID: ");        scanf("%d", &id);
                printf("Name: ");      scanf(" %99[^\n]", name);
                printf("Category: ");  scanf(" %99[^\n]", cat);
                printf("Price: ");     scanf("%f", &price);
                root = insert(root, id, name, cat, price);
                break;
            case 2: {
                printf("ID to search: "); scanf("%d", &id);
                NODE f = search(root, id);
                if (f) printf("%d %s %s %.2f\n", f->ID, f->name, f->category, f->price);
                else   printf("Product not found.\n");
                break;
            }
            case 3:
                printf("ID to delete: "); scanf("%d", &id);
                root = deleteNode(root, id);
                break;
            case 4:
                if (!root) printf("Catalogue is empty.\n");
                else{
                    printf("PID\tName\tCategory\tPrice\n");
                    display(root);
                }
                break;
            case 5: {
                NODE lo = minPrice(root), hi = maxPrice(root);
                if (!lo) { printf("Catalogue is empty.\n"); break; }
                printf("Lowest price:  %d %s %s %.2f\n", lo->ID, lo->name, lo->category, lo->price);
                printf("Highest price: %d %s %s %.2f\n", hi->ID, hi->name, hi->category, hi->price);
                break;
            }
            case 6:
                freeTree(root);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    freeTree(root);
    return 0;
}