#ifndef INTEGERSET_H
#define INTEGERSET_H

typedef struct IntegerSet IntegerSet;

IntegerSet *CreateSet(const int *arr, int size);
int IsInSet(const IntegerSet *set, int value);

#endif