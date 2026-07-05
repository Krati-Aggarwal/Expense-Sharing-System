#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/structures.h"
#include "../include/expense.h"
#include "../include/member.h"
#include "../include/utils.h"
#include "../include/fileio.h"

/* Shared by both the Equal and Unequal/Custom flows: takes the final
 * per-participant paid/share arrays and actually creates the ledger rows,
 * updates the balance sheet, and saves. */
static void CreateExpenseRows(char names[][MAX_NAME_LEN], float paidAmt[], float shareAmt[],
                               int n, float totalAmount, char refID[]) {
    int batchID = transactionCounter;
    for (int i = 0; i < n; i++) {
        Expense *newExp = (Expense *)malloc(sizeof(Expense));
        if (newExp == NULL) {
            printf("Memory allocation failed! Expense not added\n");
            return;
        }
        CopyString(newExp->name, names[i]);
        newExp->batchID = batchID;
        newExp->totalAmount = totalAmount;
        newExp->paidAmount = paidAmt[i];
        newExp->share = shareAmt[i];
        newExp->balance = paidAmt[i] - shareAmt[i];
        newExp->transactionID = transactionCounter++;
        newExp->next = NULL;

        if (newExp->balance >= -0.01f) {
            newExp->paid = 1;
            CopyString(newExp->refID, refID);
        } else {
            newExp->paid = 0;
            CopyString(newExp->refID, "-");
        }

        if (expenseList == NULL) {
            expenseList = newExp;
        } else {
            Expense *temp = expenseList;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newExp;
        }

        UpdateMemberBalance(names[i], paidAmt[i], shareAmt[i]);
    }
    SaveExpenses();
    SaveMembers();
    printf("Expense of %.2f added successfully among %d participant(s)\n", totalAmount, n);
}

/* Equal split: one payer, everyone (including the payer) owes an equal
 * share automatically -- the classic case, fewest questions asked. */
static void AddExpenseEqualSplit(void) {
    char payer[MAX_NAME_LEN];
    ReadName(payer, sizeof(payer), "Enter payer's name (alphabets only): ");
    float totalAmount = ReadPositiveFloat("Enter total bill amount: ");
    int n = ReadIntInRange("Enter total number of members (including payer): ", 1, MAX_MEMBERS);

    char names[MAX_MEMBERS][MAX_NAME_LEN];
    float paidAmt[MAX_MEMBERS];
    float shareAmt[MAX_MEMBERS];

    printf("Enter names of all %d members (use alphabets only):\n", n);
    for (int i = 0; i < n; i++) {
        char prompt[64];
        sprintf(prompt, "Member %d: ", i + 1);
        ReadName(names[i], sizeof(names[i]), prompt);
    }

    float share = totalAmount / n;
    for (int i = 0; i < n; i++) {
        shareAmt[i] = share;
        paidAmt[i] = IsSame(names[i], payer) ? totalAmount : 0;
    }

    char refID[MAX_REFID_LEN];
    ReadToken(refID, sizeof(refID), "Enter a payment reference ID for this bill: ");
    CreateExpenseRows(names, paidAmt, shareAmt, n, totalAmount, refID);
}

/* Unequal/Custom split: supports MULTIPLE payers and CUSTOM shares -- each
 * participant enters what they personally paid (0 if nothing) and what
 * they owe (their exact share). Both columns must each sum to the total
 * bill amount; the program re-prompts until they do. */
static void AddExpenseCustomSplit(void) {
    float totalAmount = ReadPositiveFloat("Enter total bill amount: ");
    int n = ReadIntInRange("Enter number of participants (anyone who paid and/or owes a share): ", 1, MAX_MEMBERS);

    char names[MAX_MEMBERS][MAX_NAME_LEN];
    float paidAmt[MAX_MEMBERS];
    float shareAmt[MAX_MEMBERS];

    while (1) {
        float sumPaid = 0, sumShare = 0;
        printf("\nEnter details for each of the %d participants:\n", n);
        for (int i = 0; i < n; i++) {
            char prompt[120];
            sprintf(prompt, "Participant %d name: ", i + 1);
            ReadName(names[i], sizeof(names[i]), prompt);
            sprintf(prompt, "Amount %s paid (0 if they didn't pay): ", names[i]);
            paidAmt[i] = ReadNonNegativeFloat(prompt);
            sprintf(prompt, "Amount %s owes (their exact share): ", names[i]);
            shareAmt[i] = ReadNonNegativeFloat(prompt);
            sumPaid += paidAmt[i];
            sumShare += shareAmt[i];
        }
        if (fabsf(sumPaid - totalAmount) > 0.01f) {
            printf("\nThe amounts paid add up to %.2f but the bill is %.2f -- they must match exactly. Let's re-enter.\n", sumPaid, totalAmount);
            continue;
        }
        if (fabsf(sumShare - totalAmount) > 0.01f) {
            printf("\nThe shares add up to %.2f but the bill is %.2f -- they must match exactly. Let's re-enter.\n", sumShare, totalAmount);
            continue;
        }
        break;
    }

    char refID[MAX_REFID_LEN];
    ReadToken(refID, sizeof(refID), "Enter a payment reference ID for this bill: ");
    CreateExpenseRows(names, paidAmt, shareAmt, n, totalAmount, refID);
}

void AddExpense(void) {
    if (currentGroup[0] == '\0') {
        printf("No group selected. Please create or switch to a group first\n");
        return;
    }

    printf("\nHow do you want to split this expense?\n");
    printf("1.Equal split (one payer, shared equally among everyone)\n");
    printf("2.Unequal / Custom split (multiple payers and/or custom shares allowed)\n");
    int splitType = ReadIntInRange("Enter choice: ", 1, 2);

    if (splitType == 1) AddExpenseEqualSplit();
    else AddExpenseCustomSplit();
}

void ViewExpense(void) {
    if (expenseList == NULL) {
        printf("No expenses recorded yet for this group\n");
        return;
    }
    printf("\n---------------------------------------------------------------------------\n");
    printf("%-15s %-8s %-8s %-9s %-6s %-10s %-8s\n", "Name", "Paid", "Share", "Balance", "Done", "TransID", "RefID");
    printf("-----------------------------------------------------------------------------\n");
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        printf("%-15s %-8.2f %-8.2f %-9.2f %-6d %-10d %-8s\n",
               temp->name, temp->paidAmount, temp->share, temp->balance, temp->paid, temp->transactionID, temp->refID);
    }
    printf("-------------------------------------------------------------------------------\n");
}

void SettlePaymentRequest(char name[], float payamt, char refID[]) {
    if (expenseList == NULL) {
        printf("No expenses recorded yet for this group\n");
        return;
    }
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        if (IsSame(temp->name, name) && temp->paid == 0) {
            if (payamt > -(temp->balance) + 0.001f) {
                printf("Payment exceeds pending amount for this entry (Rs.%.2f pending). Transaction cancelled\n", -(temp->balance));
                return;
            }
            temp->balance += payamt;
            CopyString(temp->refID, refID);
            if (temp->balance >= -0.01f) {
                temp->balance = 0;
                temp->paid = 1;
                printf("Full payment settled for %s (RefID:%s)\n", temp->name, refID);
            } else {
                printf("Partial payment of %.2f recorded for %s (RefID:%s). Pending:%.2f\n",
                       payamt, temp->name, refID, -(temp->balance));
            }

            /* Keep the balance sheet in sync. The debtor has now paid this
             * much; credit it back to whichever payer(s) actually have a
             * SURPLUS on this transaction (paidAmount > their own share),
             * proportional to that surplus -- a payer who only fronted
             * exactly their own share isn't "owed" anything and must not
             * receive a cut of someone else's repayment. */
            UpdateMemberBalance(temp->name, payamt, 0);

            float totalSurplusInBatch = 0;
            for (Expense *p = expenseList; p != NULL; p = p->next) {
                if (p->batchID == temp->batchID) {
                    float surplus = p->paidAmount - p->share;
                    if (surplus > 0.001f) totalSurplusInBatch += surplus;
                }
            }
            if (totalSurplusInBatch > 0.001f) {
                for (Expense *p = expenseList; p != NULL; p = p->next) {
                    if (p->batchID == temp->batchID) {
                        float surplus = p->paidAmount - p->share;
                        if (surplus > 0.001f) {
                            float creditShare = payamt * (surplus / totalSurplusInBatch);
                            UpdateMemberBalance(p->name, -creditShare, 0);
                        }
                    }
                }
            }

            SaveExpenses();
            SaveMembers();
            return;
        }
    }
    printf("No pending (unpaid) entry found for %s in this group's expense records\n", name);
}

void VerifyPaymentByID(char refID[]) {
    if (expenseList == NULL) {
        printf("No expenses recorded yet for this group\n");
        return;
    }
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        if (IsSame(temp->refID, refID)) {
            if (temp->paid == 1)
                printf("RefID %s is verified. %s has fully settled this payment\n", refID, temp->name);
            else
                printf("RefID %s belongs to %s but payment is still pending %.2f\n", refID, temp->name, -(temp->balance));
            return;
        }
    }
    printf("RefID %s not found in current group records\n", refID);
}

void ShowSummary(void) {
    if (expenseList == NULL) {
        printf("No expenses recorded yet for this group\n");
        return;
    }
    int total = 0, paidcount = 0, unpaidcount = 0;
    float totalexpense = 0;
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        total++;
        totalexpense += temp->share;
        if (temp->paid == 1) paidcount++; else unpaidcount++;
    }
    printf("\n======= Expense Summary for Group: %s =======\n", currentGroup);
    printf("Total ledger entries: %d\n", total);
    printf("Total of all shares : %.2f\n", totalexpense);
    printf("Settled entries     : %d\n", paidcount);
    printf("Pending entries     : %d\n", unpaidcount);
    printf("================================================================\n");
}

void ExportReport(void) {
    if (expenseList == NULL) {
        printf("No expenses recorded yet for this group\n");
        return;
    }
    char filename[100];
    sprintf(filename, "%s_report.txt", currentGroup);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error creating report file\n");
        return;
    }
    fprintf(fp, "=================== Expense Report For Group:%s ==================\n\n", currentGroup);
    fprintf(fp, "%-15s %-8s %-8s %-9s %-6s %-10s %-8s\n", "Name", "Paid", "Share", "Balance", "Done", "Id", "RefID");
    fprintf(fp, "--------------------------------------------------------------\n");
    int total = 0, paidCount = 0, unpaidCount = 0;
    float totalExpense = 0;
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        fprintf(fp, "%-15s %-8.2f %-8.2f %-9.2f %-6d %-10d %-8s\n",
                temp->name, temp->paidAmount, temp->share, temp->balance, temp->paid, temp->transactionID, temp->refID);
        total++;
        totalExpense += temp->share;
        if (temp->paid == 1) paidCount++; else unpaidCount++;
    }
    fprintf(fp, "----------------------------------------------------------------------------\n");
    fprintf(fp, "Total ledger entries: %d\n", total);
    fprintf(fp, "Total of all shares : %.2f\n", totalExpense);
    fprintf(fp, "Settled entries     : %d\n", paidCount);
    fprintf(fp, "Pending entries     : %d\n", unpaidCount);
    fprintf(fp, "==============================================================================\n");
    fclose(fp);
    printf("Report exported successfully! File saved as: %s\n", filename);
}

void SettleAll(void) {
    if (expenseList == NULL) {
        printf("No expense to settle in this group\n");
        return;
    }
    for (Expense *temp = expenseList; temp != NULL; temp = temp->next) {
        temp->balance = 0;
        temp->paid = 1;
    }
    for (Member *temp = memberList; temp != NULL; temp = temp->next) {
        temp->totalOwed = temp->totalPaid; /* net becomes 0 for everyone */
    }
    SaveExpenses();
    SaveMembers();
    printf("All expenses settled successfully for group %s\n", currentGroup);
}

void DeleteExpense(int id) {
    if (expenseList == NULL) {
        printf("No expenses recorded yet for this group\n");
        return;
    }
    Expense *temp = expenseList, *prev = NULL;
    while (temp != NULL) {
        if (temp->transactionID == id) {
            if (prev == NULL) expenseList = temp->next;
            else prev->next = temp->next;
            printf("Expense with transactionID %d (Name: %s) deleted successfully\n", id, temp->name);
            free(temp);
            SaveExpenses();
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Expense with transactionID %d not found\n", id);
}
