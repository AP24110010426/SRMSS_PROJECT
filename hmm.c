#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node* newNode(int x){
Node *p = (Node*)malloc(sizeof(Node));
p->data=x;
p->next = NULL;
return p;
}
Node* createList(int a[] , int n){
   if(n==0) return NULL;
   Node *head = newNode(a[0]);
   Node *temp = head;
   for(int i = 1 ; i < n ; i++){
    temp->next = newNode(a[i]);
    temp = temp->next;
   }
   return head;
}

Node* insertatbegin(Node *head , int val){
    Node*temp = newNode(val);
    temp->next = head;
    return temp;
}

Node * insertatend(Node* head , int val){
    Node*temp = newNode(val);
    if(head == NULL) return temp;
    Node * t = head;
    while(t->next!=NULL){
        t = t->next;
    }
    t->next = temp;
return head;
}


void printList(Node * head){
while(head){
    printf("%d ",head->data);
    head = head->next;
}
printf("\n");
}

int count(Node * head){
    int c = 0;
    while(head){
        c++;
        head = head->next;
    }
    return c;
}

int main(){
    int a[]={45,56,10,20,89};
    int n = 5;
    Node * head = createList(a,n);
    printList(head);
    printf("%d\n",count(head));
   head = insertatbegin(head,67);
    printList(head);
    printf("%d\n",count(head));
   head = insertatend(head,52);
    printList(head);
    printf("%d\n",count(head));
    return 0;
}