#ifndef UTILS_H
#define UTILS_H

int  IsSame(const char a[], const char b[]);
void CopyString(char dest[], const char src[]);

/* Safe input helpers (replace raw scanf("%s"/"%d") calls, which had no
 * bounds checking and no validation in the original code). */
int   ReadLine(char *dest, int size); /* returns 0 on EOF/stream error, 1 otherwise */
int   ReadIntInRange(const char *prompt, int min, int max);
float ReadPositiveFloat(const char *prompt);
float ReadNonNegativeFloat(const char *prompt); /* allows 0, rejects negative */
void  ReadName(char *dest, int size, const char *prompt);
void  ReadToken(char *dest, int size, const char *prompt); /* alphanumeric, no spaces - for refIDs/group names */

#endif
