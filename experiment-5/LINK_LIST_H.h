#ifndef LINKLIST_H
#define LINKLIST_H

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int data;
	struct Node* next;
} Node;

typedef struct {
	Node* head;
	int length;
} ListNode;

int ListInit(ListNode* L) {
	if (L == NULL) {
		printf("初始化链表失败，传入指针为空\n");
		return 0;
	}
	L->head = NULL;
	L->length = 0;
	return 1;
}

int ListInsert(ListNode* L, Node* p, int x) {
	if (L == NULL || p == NULL) {
		printf("插入元素失败，传入指针为空\n");
		return 0;
	}
	Node* newNode = (Node*)malloc(sizeof(Node));
	if (newNode == NULL) {
		printf("插入元素失败，内存分配失败\n");
		return 0;
	}
	newNode->data = x;
	newNode->next = p->next;
	p->next = newNode;
	L->length++;
	return 1;
}

int ListInsertLast(ListNode* L, int x) {
	if(L==NULL) {
		printf("插入元素失败，传入指针为空\n");
		return 0;
	}
	Node* newNode = (Node*)malloc(sizeof(Node));
	newNode->data = x;
	newNode->next = NULL;
	if (L->head == NULL) {
		L->head = newNode;
	} else {
		Node* curr = L->head;
		while(curr->next != NULL) {
			curr = curr->next;
		}
		curr->next = newNode;
	}
	L->length++;
	return 1;
}

int ListDelete(ListNode* L, Node* p) {
	if (L == NULL || p == NULL || p->next == NULL) {
		printf("删除元素失败，传入指针为空或无下一个节点\n");
		return 0;
	}
	Node* prev = NULL;
	Node* curr = L->head;
	while (curr != NULL && curr != p) {
		prev = curr;
		curr = curr->next;
	}
	if (curr == NULL) {
		printf("删除元素失败，节点不在链表中\n");
		return 0;
	}
	if (prev == NULL) {
		L->head = curr->next;
	} else {
		prev->next = curr->next;
	}
	free(p);
	L->length--;
	return 1;
}

int ListPrint(ListNode* L) {
	if (L == NULL) {
		printf("打印链表失败，传入指针为空\n");
		return 0;
	}
	printf("链表长度：%d\n", L->length);
	Node* curr = L->head;
	while (curr != NULL) {
		printf("%d -> ", curr->data);
		curr = curr->next;
	}
	printf("NULL\n");
	return 1;
}

int ListIsEmpty(ListNode* L) {
	if (L == NULL) {
		printf("链表未初始化\n");
		return -1;
	}
	return L->length == 0;
}

Node* FindNode(ListNode* L, int val) {
	if (L == NULL || ListIsEmpty(L) == 1) {
		return NULL; // 链表为空或无效，返回空
	}
	Node* curr = L->head;
	while (curr != NULL) {
		if (curr->data == val) {
			return curr; // 找到节点，返回指针
		}
		curr = curr->next;
	}
	return NULL; // 未找到节点
}

#endif // LINKLIST_H