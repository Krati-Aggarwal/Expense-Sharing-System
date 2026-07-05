#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/structures.h"
#include "../include/fileio.h"

void ExpenseDataFilename(const char group[], char out[]) {
    sprintf(out, "%s_data.txt", group);
}

void MemberDataFilename(const char group[], char out[]) {
    sprintf(out, "%s_members.txt", group);
}

int GroupDataExists(const char group[]) {
    char filename[100];
    ExpenseDataFilename(group, filename);
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return 0;
    fclose(fp);
    return 1;
}

void SaveExpenses(void) {
    if (currentGroup[0] == '\0') return;
    char filename[100];
    ExpenseDataFilename(currentGroup, filename);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file to save expenses: %s\n", filename);
        return;
    }
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        fprintf(fp, "%s %d %.2f %.2f %.2f %.2f %d %d %s\n",
                temp->name, temp->batchID, temp->totalAmount, temp->paidAmount, temp->share, temp->balance,
                temp->paid, temp->transactionID, temp->refID);
    }
    fclose(fp);
}

void LoadExpenses(void) {
    FreeExpenseList();
    expenseList = NULL;
    transactionCounter = 100;

    char filename[100];
    ExpenseDataFilename(currentGroup, filename);
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return; /* brand new group: nothing to load yet */

    Expense *last = NULL;
    int maxID = 99;
    while (1) {
        Expense *node = (Expense *)malloc(sizeof(Expense));
        if (node == NULL) { printf("Memory allocation failed while loading.\n"); break; }
        int got = fscanf(fp, "%49s %d %f %f %f %f %d %d %29s",
                          node->name, &node->batchID, &node->totalAmount, &node->paidAmount, &node->share, &node->balance,
                          &node->paid, &node->transactionID, node->refID);
        if (got != 9) { free(node); break; }
        node->next = NULL;
        if (node->transactionID > maxID) maxID = node->transactionID;
        if (expenseList == NULL) expenseList = node; else last->next = node;
        last = node;
    }
    fclose(fp);
    transactionCounter = maxID + 1; /* prevents ID collisions after reload */
}

void SaveMembers(void) {
    if (currentGroup[0] == '\0') return;
    char filename[100];
    MemberDataFilename(currentGroup, filename);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file to save balance sheet: %s\n", filename);
        return;
    }
    for (Member *temp = memberList; temp != NULL; temp = temp->next) {
        fprintf(fp, "%s %.2f %.2f\n", temp->name, temp->totalPaid, temp->totalOwed);
    }
    fclose(fp);
}

void LoadMembers(void) {
    FreeMemberList();
    memberList = NULL;

    char filename[100];
    MemberDataFilename(currentGroup, filename);
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return;

    Member *last = NULL;
    while (1) {
        Member *node = (Member *)malloc(sizeof(Member));
        if (node == NULL) { printf("Memory allocation failed while loading.\n"); break; }
        int got = fscanf(fp, "%49s %f %f", node->name, &node->totalPaid, &node->totalOwed);
        if (got != 3) { free(node); break; }
        node->next = NULL;
        if (memberList == NULL) memberList = node; else last->next = node;
        last = node;
    }
    fclose(fp);
}

void FreeExpenseList(void) {
    Expense *temp;
    while (expenseList != NULL) {
        temp = expenseList;
        expenseList = expenseList->next;
        free(temp);
    }
}

void FreeMemberList(void) {
    Member *temp;
    while (memberList != NULL) {
        temp = memberList;
        memberList = memberList->next;
        free(temp);
    }
}
