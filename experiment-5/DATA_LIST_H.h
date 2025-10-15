#ifndef DATA_LIST_H
#define DATA_LIST_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Data{
	int no;
	char name[10];
	int depno;
	float salary;
}Data;

typedef struct Node {
	Data data;
	struct Node* next;
}Node;

typedef struct List {
	Node* head;
	int length;
}Node_List;

//初始化链表
int EmpListInit(Node_List* L) {
	if (L == NULL) {
		printf("初始化链表失败\n");
	}
	L->head = NULL;
	L->length = 0;
	return 1;
}

//添加节点
int EmpAdd(Node_List* L, Node emp) {
	if (L == NULL) {
		printf("链表未初始化\n");
		return 0;
	}
	Node* newNode = (Node*)malloc(sizeof(Node));
	if(newNode == NULL) {
		printf("内存分配失败\n");
		return 0;
	}
	newNode->data = emp.data;
	newNode->next = NULL;
	if (L->head == NULL) {
		L->head = newNode;
	} else {
		Node* p = L->head;
		while(p->next != NULL) {
			p = p->next;
		}
		p->next = newNode;
	}
	L->length++;
	return 1;
}

//显示所有节点
void EmpShowAll(Node_List* L) {
	if (L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return;
	}
	printf("员工信息列表:\n");
	Node* curr = L->head;
	while (curr != NULL) {
		printf("工号: %d, 姓名: %s, 部门号: %d, 薪水: %.2f\n", curr->data.no, curr->data.name, curr->data.depno, curr->data.salary);
		curr = curr->next;
	}
	printf("\n");
}

//显示部门所有员工
void EmpShowOnlyDe(Node_List* L, int depno) {
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return;
	}
	printf("部门号为 %d 的员工信息:\n", depno);
	Node* curr = L->head;
	int count = 0;
	while(curr != NULL) {
		if(curr->data.depno == depno) {
			printf("工号: %d, 姓名: %s, 部门号: %d, 薪水: %.2f\n", curr->data.no, curr->data.name, curr->data.depno, curr->data.salary);
			count++;
		}
		curr = curr->next;
	}
	
	if(count == 0) {
		printf("该部门没有员工\n");
	}
	printf("\n");
}

//删除指定工号的员工
int EmpDeleteOnEmpNo(Node_List* L, int no) {
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return 0;
	}
	Node* curr = L->head;
	Node* prev = NULL;
	while(curr != NULL) {
		if(curr->data.no == no) {
			if(prev == NULL) {
				L->head = curr->next;
			} else {
				prev->next = curr->next;
			}
			free(curr);
			L->length--;
			printf("删除工号为 %d 的员工成功\n", no);
			return 1;
		}
		prev = curr;
		curr = curr->next;
	}
	printf("未找到工号为 %d 的员工\n", no);
	return 0;
}

//销毁链表
void EmpClearAll(Node_List* L){
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return;
	}
	Node* curr = L->head;
	while(curr != NULL) {
		Node* temp = curr;
		curr = curr->next;
		free(temp);
	}
	L->head = NULL;
	L->length = 0;
	free(L);
	printf("删除成功\n");
}

//按姓名查找员工
void EmpFindByName(Node_List* L, const char* name){
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return;
	}
	Node* curr = L->head;
	int count = 0;
	while(curr != NULL) {
		if(strcmp(curr->data.name, name) == 0) {
			printf("工号: %d, 姓名: %s, 部门号: %d, 薪水: %.2f\n", curr->data.no, curr->data.name, curr->data.depno, curr->data.salary);
			count++;
		}
		curr = curr->next;
	}
	if(count == 0) {
		printf("未找到姓名为 %s 的员工\n", name);
	}
	printf("\n");
}

//按姓名模糊查找员工
void EmpFindByNameFuzzy(Node_List* L, const char* substr){
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return;
	}
	printf("模糊查询包含 \"%s\" 的员工:\n", substr);
	Node* curr = L->head;
	int count = 0;
	while(curr != NULL) {
		if(strstr(curr->data.name, substr) != NULL) {
			printf("工号: %d, 姓名: %s, 部门号: %d, 薪水: %.2f\n", curr->data.no, curr->data.name, curr->data.depno, curr->data.salary);
			count++;
		}
		curr = curr->next;
	}
	if(count == 0) {
		printf("未找到包含 \"%s\" 的员工\n", substr);
	}
	printf("\n");
}

//按薪水范围查找员工
void EmpFindBySalaryRange(Node_List* L, float min, float max){
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return;
	}
	printf("薪水在 %.2f 到 %.2f 之间的员工:\n", min, max);
	Node* curr = L->head;
	int count = 0;
	while(curr != NULL) {
		if(curr->data.salary >= min && curr->data.salary <= max) {
			printf("工号: %d, 姓名: %s, 部门号: %d, 薪水: %.2f\n", curr->data.no, curr->data.name, curr->data.depno, curr->data.salary);
			count++;
		}
		curr = curr->next;
	}
	if(count == 0) {
		printf("未找到薪水在 %.2f 到 %.2f 之间的员工\n", min, max);
	}
	printf("\n");
}

//按薪水排序
Node_List* EmpSortBySalary(Node_List* L){
	if(L == NULL || L->head == NULL) {
		printf("链表为空\n");
		return L;
	}
	Node_List* sortedList = (Node_List*)malloc(sizeof(Node_List));
	EmpListInit(sortedList);

	Node* curr = L->head;
	while(curr != NULL) {
		//复制员工信息
		Node* newNode = (Node*)malloc(sizeof(Node));
		newNode->data = curr->data;
		newNode->next = NULL;
		
		//插入到排序后的链表中
		Node* prev_sort = NULL;
		Node* curr_sort = sortedList->head;
		while(curr_sort != NULL && curr_sort->data.salary < newNode->data.salary) {
			prev_sort = curr_sort;
			curr_sort = curr_sort->next;
		}

		//插入节点
		Node* insertNode = (Node*)malloc(sizeof(Node));
		if(insertNode == NULL) {
			printf("内存分配失败\n");
			return NULL;
		}
		*insertNode = *newNode;

		if(prev_sort == NULL) {
			insertNode->next = sortedList->head;
			sortedList->head = insertNode;
		} else {
			insertNode->next = prev_sort->next;
			prev_sort->next = insertNode;
		}

		sortedList->length++;
		curr = curr->next;

	}
	printf("排序成功\n");
	return sortedList;
}


#endif // !DATA_LIST_H
