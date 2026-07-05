#include <stdio.h>
#include "../include/structures.h"
#include "../include/utils.h"
#include "../include/group.h"
#include "../include/expense.h"
#include "../include/member.h"
#include "../include/fileio.h"

/* Global state (declared extern in structures.h) */
Expense *expenseList = NULL;
Member  *memberList = NULL;
int      transactionCounter = 100;
char     currentGroup[MAX_GROUP_LEN] = "";

int main(void) {
    int running = 1;
    printf("Welcome to EXPENSE SHARING SYSTEM\n");

    while (running) {
        printf("\n--- Group Management ---\n");
        printf("1.Create new group\n");
        printf("2.Switch to existing group\n");
        printf("3.Exit\n");
        int choice = ReadIntInRange("Enter choice: ", 1, 3);

        if (choice == 1) {
            char groupname[MAX_NAME_LEN];
            ReadToken(groupname, sizeof(groupname), "Enter new group name: ");
            CreateGroup(groupname);
        } else if (choice == 2) {
            char groupname[MAX_NAME_LEN];
            ReadToken(groupname, sizeof(groupname), "Enter group name to switch to: ");
            SwitchGroup(groupname);
        } else {
            printf("Exiting Program...\n");
            running = 0;
        }

        while (currentGroup[0] != '\0') {
            printf("\n--- Expense Sharing System (%s) ---\n", currentGroup);
            printf("1.Add Expense\n");
            printf("2.View Expense\n");
            printf("3.Settle payment\n");
            printf("4.Verify payment by refID\n");
            printf("5.Show summary\n");
            printf("6.Export report\n");
            printf("7.Settle All\n");
            printf("8.Delete expense\n");
            printf("9.Show balance sheet (who owes / gets back)\n");
            printf("10.Simplify debts (minimum settlement plan)\n");
            printf("11.Back to group menu\n");
            int c = ReadIntInRange("Enter choice: ", 1, 11);

            switch (c) {
                case 1: AddExpense(); break;
                case 2: ViewExpense(); break;
                case 3: {
                    char name[MAX_NAME_LEN], refID[MAX_REFID_LEN];
                    ReadName(name, sizeof(name), "Enter your name: ");
                    float payamt = ReadPositiveFloat("Enter payment amount: ");
                    ReadToken(refID, sizeof(refID), "Enter your payment reference ID: ");
                    SettlePaymentRequest(name, payamt, refID);
                    break;
                }
                case 4: {
                    char refID[MAX_REFID_LEN];
                    ReadToken(refID, sizeof(refID), "Enter payment refID to verify: ");
                    VerifyPaymentByID(refID);
                    break;
                }
                case 5: ShowSummary(); break;
                case 6: ExportReport(); break;
                case 7: SettleAll(); break;
                case 8: {
                    int id = ReadIntInRange("Enter transactionID of expense to delete: ", 0, 1000000);
                    DeleteExpense(id);
                    break;
                }
                case 9: ShowBalanceSheet(); break;
                case 10: SimplifyDebts(); break;
                case 11:
                    SaveExpenses();
                    SaveMembers();
                    currentGroup[0] = '\0';
                    break;
            }
        }
    }

    FreeExpenseList();
    FreeMemberList();
    return 0;
}
