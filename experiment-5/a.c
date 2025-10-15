
#define _CRT_SECURE_NO_WARNINGS 1 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LINK_LIST_H.h"

void Menu() {
	printf("1. 初始化链表\n");
	printf("2. 插入元素\n");
	printf("3. 在末尾插入元素\n");
	printf("4. 删除元素\n");
	printf("5. 统计信息\n");
	printf("6. 退出\n");
}

int main() {
	int choice, flaginit=0;
	ListNode L;
	Node* p;
	while (1) {
		Menu();
		printf("请输入:");
		scanf("%d", &choice);
		getchar();
		switch (choice) {
		case 1: 
			if (ListInit(&L)) { 
				printf("链表初始化成功\n");
				flaginit = 1;
			}
			break;
		
		case 2:
			if (!flaginit) {
				printf("请先初始化链表\n");
				break;
			}
			int x;               // 要插入的元素值（int类型）
			int targetVal;       // 目标节点的值（要在该节点后插入，int类型）
			Node* pInsert = NULL;// 存储找到的目标节点指针（Node*类型）

			printf("请输入要插入的元素值:\n");
			scanf("%d", &x);
			printf("请输入要插入位置的节点值(插入到该节点后):\n");
			scanf("%d", &targetVal);

			// 查找目标节点，用Node*类型的pInsert接收结果
			pInsert = FindNode(&L, targetVal);
			if (pInsert == NULL) {
				printf("未找到该节点，插入失败\n");
				break;
			}

			// 调用插入函数（传入Node*类型的指针）
			if (ListInsert(&L, pInsert, x)) {
				printf("插入元素成功\n");
			}
			else {
				printf("插入元素失败\n");
			}
			break;

		case 3:
			if (!flaginit){
				printf("请先初始化链表\n");
				break;
			}
			int val; // 要插入的元素值（int类型）
			printf("请输入要插入的元素值:");
			scanf("%d", &val);
			if (ListInsertLast(&L, val)) {
				printf("插入元素成功\n");
			}
			else {
				printf("插入元素失败\n");
			}
			break;

		case 4:
			if (!flaginit) {
				printf("请先初始化链表\n");
				break;
			}
			int delVal;          // 要删除的节点值（int类型）
			Node* pDelete = NULL;// 存储找到的待删除节点指针（Node*类型）

			printf("请输入要删除的节点值:"); // 修正提示文字
			scanf("%d", &delVal);

			// 查找待删除节点，用Node*类型的pDelete接收结果
			pDelete = FindNode(&L, delVal);
			if (pDelete == NULL) {
				printf("未找到该节点，删除失败\n");
				break;
			}

			if (ListDelete(&L, pDelete)) {
				printf("删除元素成功\n");
			}
			else {
				printf("删除元素失败\n");
			}
			break;


		case 5:
			if (!flaginit) {
				printf("请先初始化链表\n");
				break;
			}
			ListPrint(&L);
			break;

		case 6:
			exit(0);
		}

	}
	return 0;
}
