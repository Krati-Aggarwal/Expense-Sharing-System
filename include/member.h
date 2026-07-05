#ifndef MEMBER_H
#define MEMBER_H

#include "structures.h"

/* Finds a member by name, creating a new node (0 balances) if not present. */
Member *FindOrCreateMember(char name[]);

/* Called once per participant, per AddExpense(): adds what they paid and
 * what they owe to their running totals so the balance sheet stays
 * accurate for any mix of multiple payers / unequal shares. */
void UpdateMemberBalance(char name[], float paidAmount, float share);

void ShowBalanceSheet(void);

/* Greedy debt-simplification: repeatedly matches the biggest creditor with
 * the biggest debtor so the group can settle up in the fewest possible
 * transactions (the same idea real expense-splitting apps use). */
void SimplifyDebts(void);

#endif
