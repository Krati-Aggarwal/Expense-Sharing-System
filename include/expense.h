#ifndef EXPENSE_H
#define EXPENSE_H

void AddExpense(void);
void ViewExpense(void);
void SettlePaymentRequest(char name[], float payamt, char refID[]);
void VerifyPaymentByID(char refID[]);
void ShowSummary(void);
void ExportReport(void);
void SettleAll(void);
void DeleteExpense(int id);

#endif
