#define _CRT_SECURE_NO_WARNINGS 1
#include "DATA_LIST_H.h"

// 菜单显示
void Menu() {
    printf("\n===== 职工信息管理系统 =====");
    printf("\n1. 初始化链表");
    printf("\n2. 增加职工记录");
    printf("\n3. 显示所有职工");
    printf("\n4. 显示指定部门职工");
    printf("\n5. 删除指定职工（按编号）");
    printf("\n6. 清空所有职工");
    printf("\n7. 精确查找（按姓名）");
    printf("\n8. 模糊查找（按姓名）");
    printf("\n9. 工资范围查找");
    printf("\n10. 工资递增排序（新链表）");
    printf("\n0. 退出系统");
    printf("\n===========================");
}

// 输入职工信息（无问题）
Node InputEmpNode() {
    Node empNode;
    // 1. 读取职工编号（整数，校验输入类型）
    while (1) {
        printf("请输入职工编号（整数）：");
        if (scanf("%d", &empNode.data.no) == 1) {
            getchar(); // 吸收编号后的换行符
            break;
        }
        else {
            printf("输入错误！请输入整数编号\n");
            while (getchar() != '\n'); // 清空错误输入（如字母、浮点数）
        }
    }

    // 2. 读取姓名（处理换行符）
    printf("请输入姓名（最多9字）：");
    fgets(empNode.data.name, 10, stdin);
    // 去除fgets自带的换行符（无论输入长度是否满9字）
    size_t len = strlen(empNode.data.name);
    if (len > 0 && empNode.data.name[len - 1] == '\n') {
        empNode.data.name[len - 1] = '\0';
    }

    // 3. 读取部门号（整数，校验输入类型）
    while (1) {
        printf("请输入部门号（整数）：");
        if (scanf("%d", &empNode.data.depno) == 1) {
            getchar(); // 吸收部门号后的换行符
            break;
        }
        else {
            printf("输入错误！请输入整数部门号\n");
            while (getchar() != '\n'); // 清空错误输入
        }
    }

    // 4. 读取工资（浮点数，校验输入类型）
    while (1) {
        printf("请输入工资（如3500.50）：");
        if (scanf("%f", &empNode.data.salary) == 1) {
            getchar(); // 吸收工资后的换行符
            break;
        }
        else {
            printf("输入错误！请输入数字工资\n");
            while (getchar() != '\n'); // 清空错误输入
        }
    }

    empNode.next = NULL;
    return empNode;
}

int main() {
    Node_List list;
    Node_List* sortedList = NULL;
    int choice, flagInit = 0;

    while (1) {
        Menu();
        printf("\n请输入操作编号：");
        // 处理非数字输入
        if (scanf("%d", &choice) != 1) {
            printf("\n输入错误！请输入0-10之间的数字\n");
            while (getchar() != '\n'); // 清空缓冲区
            continue;
        }
        getchar(); // 吸收换行符

        switch (choice) {
        case 1:
            if (EmpListInit(&list)) {
                printf("链表初始化成功！\n");
                flagInit = 1;
            }
            else {
                printf("链表初始化失败！\n");
            }
            break;

        case 2:
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            EmpAdd(&list, InputEmpNode());
            break;

        case 3:
            EmpShowAll(&list);
            break;

        case 4: // 修正：调用头文件中的EmpShowOnlyDe
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            int dep;
            printf("请输入要查询的部门号：");
            scanf("%d", &dep);
            EmpShowOnlyDe(&list, dep); // 函数名与头文件一致
            break;

        case 5: // 修正：调用头文件中的EmpDeleteOnEmpNo
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            int no;
            printf("请输入要删除的职工编号：");
            scanf("%d", &no);
            EmpDeleteOnEmpNo(&list, no); // 函数名与头文件一致
            break;

        case 6:
            EmpClearAll(&list);
            break;

        case 7:
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            char name[10];
            printf("请输入要查找的姓名：");
            fgets(name, 10, stdin);
            name[strcspn(name, "\n")] = '\0';
            EmpFindByName(&list, name);
            break;

        case 8:
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            char substr[10];
            printf("请输入模糊查找的子串：");
            fgets(substr, 10, stdin);
            substr[strcspn(substr, "\n")] = '\0';
            EmpFindByNameFuzzy(&list, substr);
            break;

        case 9:
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            float min, max;
            printf("请输入工资下限：");
            scanf("%f", &min);
            printf("请输入工资上限：");
            scanf("%f", &max);
            EmpFindBySalaryRange(&list, min, max);
            break;

        case 10:
            if (!flagInit) {
                printf("请先初始化链表（选择1）！\n");
                break;
            }
            // 释放之前的排序链表
            if (sortedList != NULL) {
                EmpClearAll(sortedList);
                free(sortedList);
                sortedList = NULL;
            }
            sortedList = EmpSortBySalary(&list);
            if (sortedList != NULL) {
                printf("排序后的职工列表：\n");
                EmpShowAll(sortedList);
            }
            break;

        case 0:
            // 退出前释放内存
            EmpClearAll(&list);
            if (sortedList != NULL) {
                EmpClearAll(sortedList);
                free(sortedList);
            }
            printf("退出系统成功！\n");
            return 0;

        default:
            printf("输入错误！请输入0-10之间的数字\n");
            break;
        }
    }
}