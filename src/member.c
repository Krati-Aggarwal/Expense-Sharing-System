#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/structures.h"
#include "../include/member.h"
#include "../include/utils.h"
#include "../include/fileio.h"

Member *FindOrCreateMember(char name[]) {
    for (Member *temp = memberList; temp != NULL; temp = temp->next) {
        if (IsSame(temp->name, name)) return temp;
    }
    Member *node = (Member *)malloc(sizeof(Member));
    strcpy(node->name, name);
    node->totalPaid = 0;
    node->totalOwed = 0;
    node->next = memberList;
    memberList = node;
    return node;
}

void UpdateMemberBalance(char name[], float paidAmount, float share) {
    Member *m = FindOrCreateMember(name);
    m->totalPaid += paidAmount;
    m->totalOwed += share;
}

void ShowBalanceSheet(void) {
    if (memberList == NULL) {
        printf("No members recorded yet for this group\n");
        return;
    }
    printf("\n======= Balance Sheet for Group: %s =======\n", currentGroup);
    printf("%-15s %-12s %-12s %-12s %s\n", "Name", "Paid", "Owes(share)", "Net", "Status");
    printf("--------------------------------------------------------------\n");
    for (Member *temp = memberList; temp != NULL; temp = temp->next) {
        float net = temp->totalPaid - temp->totalOwed;
        const char *status = (net > 0.01f) ? "gets back" : (net < -0.01f) ? "owes" : "settled up";
        printf("%-15s %-12.2f %-12.2f %-12.2f %s\n", temp->name, temp->totalPaid, temp->totalOwed, net, status);
    }
    printf("================================================================\n");
}

void SimplifyDebts(void) {
    if (memberList == NULL) {
        printf("No members recorded yet for this group\n");
        return;
    }
    int n = 0;
    for (Member *temp = memberList; temp != NULL; temp = temp->next) n++;

    char (*names)[MAX_NAME_LEN] = malloc(n * MAX_NAME_LEN);
    float *net = malloc(n * sizeof(float));
    int i = 0;
    for (Member *temp = memberList; temp != NULL; temp = temp->next, i++) {
        strcpy(names[i], temp->name);
        net[i] = temp->totalPaid - temp->totalOwed;
    }

    printf("\n======= Simplified Settlement Plan for Group: %s =======\n", currentGroup);
    int anyTransaction = 0;
    while (1) {
        int maxIdx = 0, minIdx = 0;
        for (int k = 1; k < n; k++) {
            if (net[k] > net[maxIdx]) maxIdx = k;
            if (net[k] < net[minIdx]) minIdx = k;
        }
        if (net[maxIdx] <= 0.01f || net[minIdx] >= -0.01f) break; /* everyone settled */

        float amount = net[maxIdx] < -net[minIdx] ? net[maxIdx] : -net[minIdx];
        printf("%s pays %s Rs.%.2f\n", names[minIdx], names[maxIdx], amount);
        net[maxIdx] -= amount;
        net[minIdx] += amount;
        anyTransaction = 1;
    }
    if (!anyTransaction) printf("Everyone is already settled up. No payments needed.\n");
    printf("========================================================================\n");

    free(names);
    free(net);
}
