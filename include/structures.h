#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_NAME_LEN   50
#define MAX_MEMBERS    20
#define MAX_REFID_LEN  30
#define MAX_GROUP_LEN  50

/* One row per participant, per transaction. A "participant" is anyone
 * who either paid towards the bill, owes a share of it, or both -- this
 * single row design is what lets one transaction have MULTIPLE payers
 * (e.g. Amit paid 300, Bala paid 200) and CUSTOM/unequal shares
 * (e.g. Amit owes 250, Bala owes 250) instead of forcing one payer and
 * an equal split. */
typedef struct Expense {
    char  name[MAX_NAME_LEN];
    int   batchID;         /* groups all rows created by one AddExpense() call,
                             * so settlements can find & credit the other
                             * payers of THIS transaction (see expense.c)     */
    float totalAmount;     /* total bill amount for this transaction        */
    float paidAmount;      /* what this person actually paid (0 if none)    */
    float share;           /* what this person owes for this bill           */
    float balance;         /* paidAmount - share: >0 = owed money back,
                             * <0 = still owes money, 0 = even              */
    int   paid;            /* 1 if this row needs no further payment        */
    int   transactionID;   /* unique ID for this row (used to View/Delete)  */
    char  refID[MAX_REFID_LEN];
    struct Expense *next;
} Expense;

/* One node per unique person in the group. This is the NEW balance-sheet
 * layer: it aggregates every transaction so we know, overall, who is owed
 * money and who owes money -- independent of individual transaction rows. */
typedef struct Member {
    char  name[MAX_NAME_LEN];
    float totalPaid;   /* sum of bill amounts this member has paid for the group */
    float totalOwed;   /* sum of shares this member owes across all expenses     */
    struct Member *next;
} Member;

extern Expense *expenseList;
extern Member  *memberList;
extern int      transactionCounter;
extern char     currentGroup[MAX_GROUP_LEN];

#endif
