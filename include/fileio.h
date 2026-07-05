#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>

/* Builds "<group>_data.txt" and "<group>_members.txt" -- used consistently
 * everywhere now (the original code checked one filename in CreateGroup/
 * SwitchGroup but saved to a different one, silently breaking duplicate-
 * group detection). */
void ExpenseDataFilename(const char group[], char out[]);
void MemberDataFilename(const char group[], char out[]);

int  GroupDataExists(const char group[]);

void SaveExpenses(void);
void LoadExpenses(void);
void SaveMembers(void);
void LoadMembers(void);

void FreeExpenseList(void);
void FreeMemberList(void);

#endif
