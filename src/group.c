#include <stdio.h>
#include <string.h>
#include "../include/structures.h"
#include "../include/group.h"
#include "../include/fileio.h"
#include "../include/utils.h"

void CreateGroup(char groupname[]) {
    if (groupname[0] == '\0') {
        printf("Invalid group name\n");
        return;
    }
    if (GroupDataExists(groupname)) {
        while (1) {
            printf("A group with name '%s' already exists\n", groupname);
            printf("1.Overwrite (create new empty group)\n");
            printf("2.Switch to existing group (load data)\n");
            printf("3.Enter a different group name\n");
            int choice = ReadIntInRange("Enter choice (1/2/3): ", 1, 3);
            if (choice == 1) {
                FreeExpenseList(); expenseList = NULL;
                FreeMemberList();  memberList = NULL;
                strcpy(currentGroup, groupname);
                transactionCounter = 100;
                SaveExpenses();
                SaveMembers();
                printf("Group '%s' created (existing data overwritten)\n", currentGroup);
                return;
            } else if (choice == 2) {
                strcpy(currentGroup, groupname);
                LoadExpenses();
                LoadMembers();
                printf("Switched to existing group '%s'\n", currentGroup);
                return;
            } else {
                char newName[MAX_NAME_LEN];
                ReadToken(newName, sizeof(newName), "Enter new group name: ");
                CreateGroup(newName);
                return;
            }
        }
    } else {
        strcpy(currentGroup, groupname);
        FreeExpenseList(); expenseList = NULL;
        FreeMemberList();  memberList = NULL;
        transactionCounter = 100;
        SaveExpenses();
        SaveMembers();
        printf("New group '%s' created and ready\n", currentGroup);
    }
}

void SwitchGroup(char groupname[]) {
    if (groupname[0] == '\0') {
        printf("Invalid group name\n");
        return;
    }
    if (!GroupDataExists(groupname)) {
        printf("Group '%s' not found\n", groupname);
        while (1) {
            printf("1.Create new group with this name\n");
            printf("2.Enter a different name\n");
            printf("3.Cancel\n");
            int choice = ReadIntInRange("Enter choice (1/2/3): ", 1, 3);
            if (choice == 1) { CreateGroup(groupname); return; }
            else if (choice == 2) {
                char newName[MAX_NAME_LEN];
                ReadToken(newName, sizeof(newName), "Enter group name to switch: ");
                SwitchGroup(newName);
                return;
            } else { printf("Switch group cancelled\n"); return; }
        }
    } else {
        strcpy(currentGroup, groupname);
        LoadExpenses();
        LoadMembers();
        printf("Switched to group '%s'\n", currentGroup);
    }
}
