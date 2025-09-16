/*
 * ===============================================================
 * 
 *     Filename:  Project5.cpp
 * 
 * Description:  ECE 312H Project 5.
 * 
 *      Created:  03/09/2025
 *          EID:  pk23377
 *         Email:  pkrishnan@utexas.edu
 *        Author:  Pranav Krishnan
 *    Provenance:  I certify that all code contained herein is mine
 *                 alone except where otherwise noted.
 * 
 * ===============================================================
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "Set.h"

/*
 *     Description: Destroys a set by freeing its memory.
 *  Input parameters: Set* self: Pointer to the set to be destroyed.
 *      Return value: void
 * In/Out parameters: self->elements is freed.
 */
void destroySet(Set* self)
{
    free(self->elements);
}

/*
 *     Description: Initializes an empty set.
 *  Input parameters: Set* self: Pointer to the set to initialize.
 *      Return value: void
 * In/Out parameters: self->len is set to 0 and self->elements to NULL.
 */
void createEmptySet(Set* self)
{
    self->len = 0;
    self->elements = nullptr;
}

/*
 *     Description: Initializes a set containing a single element.
 *  Input parameters: Set* self: Pointer to the set to initialize.
 *                    int x: The element to insert.
 *      Return value: void
 * In/Out parameters: self->elements is allocated with one element.
 */
void createSingletonSet(Set* self, int x)
{
    self->elements = (int*) malloc(sizeof(int));
    self->elements[0] = x;
    self->len = 1;
}

/*
 *     Description: Creates a copy of another set.
 *  Input parameters: Set* self: Pointer to the destination set.
 *                    const Set* other: Pointer to the source set.
 *      Return value: void
 * In/Out parameters: self->elements is allocated and filled with other’s elements.
 */
void createCopySet(Set* self, const Set* other)
{
    self->elements = (int*) malloc(other->len * sizeof(int));
    for (int k = 0; k < other->len; k += 1) {
        self->elements[k] = other->elements[k];
    }
    self->len = other->len;
}

/*
 *     Description: Assigns one set to the other set.
 *  Input parameters: Set* self: Pointer to the destination set.
 *                    const Set* other: Pointer to the source set.
 *      Return value: void
 * In/Out parameters: self is modified to become a copy of other.
 */
void assignSet(Set* self, const Set* other)
{
    if (self == other) {
        return;
    }

    destroySet(self);
    createCopySet(self, other);
}

/*
 *     Description: Recursively performs binary search as shown in class. 
 *  Input parameters: int set[]: Array of sorted integers.
 *                    int left: Left index of the search range.
 *                    int right: Right index of the search range.
 *                    int val: The value to search for.
 *      Return value: bool: true if val is found, false otherwise.
 * In/Out parameters: None.
 */
bool bisearch(int set[], int left, int right, int val)
{
    if (left > right) {
        return false;
    }
    int mid = left + (right - left) / 2;
    if (set[mid] == val) {
        return true;
    }
    if (set[mid] > val) {
        return bisearch(set, left, mid - 1, val);
    } else {
        return bisearch(set, mid + 1, right, val);
    }
}

/*
 *     Description: Determines if x is a member of the set.
 *  Input parameters: const Set* self: Pointer to the set.
 *                    int x: The element to check.
 *      Return value: bool: true if x is in the set, false otherwise.
 * In/Out parameters: None.
 */
bool isMemberSet(const Set* self, int x)
{
    return bisearch(self->elements, 0, self->len - 1, x);
}

/*
 *     Description: Inserts the element x into the set while keeping set in sorted order.
 *  Input parameters: Set* self: Pointer to the set.
 *                    int x: The element to insert.
 *      Return value: void
 * In/Out parameters: self->elements and self->len are updated.
 */
void insertSet(Set* self, int x)
{
    if (self->len == 0) {
        self->elements = (int*) malloc(sizeof(int));
        self->elements[0] = x;
        self->len = 1;
        return;
    }
    if (x > self->elements[self->len - 1]) {
        self->len++;
        self->elements = (int*) realloc(self->elements, (sizeof(int) * self->len));
        self->elements[self->len - 1] = x;
        return;
    }
    for (int i = 0; i < self->len; i++) {
        if (self->elements[i] == x) {
            return;
        }
        if (x < self->elements[i]) {
            self->len++;
            self->elements = (int*) realloc(self->elements, (sizeof(int) * self->len));
            // Shift elements to the right
            for (int j = self->len - 1; j > i; j--) {
                self->elements[j] = self->elements[j - 1];
            }
            self->elements[i] = x;
            return;
        }
    }
}

/*
 *     Description: Removes x from the set if it exists.
 *  Input parameters: Set* self: Pointer to the set.
 *                    int x: The element to remove.
 *      Return value: void
 * In/Out parameters: self->elements and self->len are updated.
 */
void removeSet(Set* self, int x)
{
    if (self->len == 0) {
        return;
    }
    for (int i = 0; i < self->len; i++) {
        if (self->elements[i] == x) {
            // Shift elements left to overwrite the removed element
            for (int j = i; j < self->len - 1; j++) {
                self->elements[j] = self->elements[j + 1];
            }
            self->len--;
            return;
        }
    }
}

/*
 *     Description: Displays the set in a readable format.
 *  Input parameters: const Set* self: Pointer to the set.
 *      Return value: void
 * In/Out parameters: None.
 */
void displaySet(const Set* self)
{
    int k;

    printf("{");

    if (self->len == 0) {
        printf("}");
    } else {
        for (k = 0; k < self->len; k += 1) {
            if (k < self->len - 1) {
                printf("%d,", self->elements[k]);
            } else {
                printf("%d}", self->elements[k]);
            }
        }
    }
}

/*
 *     Description: Checks if two sets are equal.
 *  Input parameters: const Set* self: Pointer to the first set.
 *                    const Set* other: Pointer to the second set.
 *      Return value: bool: true if both sets have the same elements.
 * In/Out parameters: None.
 */
bool isEqualToSet(const Set* self, const Set* other)
{
    if (self->len != other->len) {
        return false;
    }
    for (int i = 0; i < self->len; i += 1) {
        if (self->elements[i] != other->elements[i]) {
            return false;
        }
    }
    return true;
}

/*
 *     Description: Determines if self is a subset of other.
 *  Input parameters: const Set* self: Pointer to the potential subset.
 *                    const Set* other: Pointer to the set to compare.
 *      Return value: bool: true if every element in self is also in other.
 * In/Out parameters: None.
 */
bool isSubsetOf(const Set* self, const Set* other)
{
    if (self->len == 0) {
        return true;
    }
    int k = 0;
    for (int i = 0; i < self->len; i += 1) {
        while (k < other->len && other->elements[k] < self->elements[i]) {
            k++;
        }
        if (k >= other->len || other->elements[k] != self->elements[i]) {
            return false;
        }
        k++;
    }
    return true;
}

/*
 *     Description: Checks if the set is empty.
 *  Input parameters: const Set* self: Pointer to the set.
 *      Return value: bool: true if the set has no elements.
 * In/Out parameters: None.
 */
bool isEmptySet(const Set* self)
{
    return self->len == 0;
}

/*
 *     Description: Updates self by keeping only elements that are also in other.
 *  Input parameters: Set* self: Pointer to the set to update.
 *                    const Set* other: Pointer to the set to intersect with.
 *      Return value: void
 * In/Out parameters: self->elements and self->len are updated.
 */
void intersectFromSet(Set* self, const Set* other)
{
    int k = 0;
    int j = 0;
    int i = 0;
    int* newself = (int*) malloc(sizeof(int) * self->len);
    while (i < self->len && k < other->len) {
        if (other->elements[k] == self->elements[i]) {
            newself[j] = self->elements[i];
            j++;
            i++;
            k++;
        } else if (other->elements[k] > self->elements[i]) {
            i++;
        } else {
            k++;
        }
    }
    free(self->elements);
    self->elements = newself;
    self->len = j;
}

/*
 *     Description: Removes from self any elements that are also in other.
 *  Input parameters: Set* self: Pointer to the set to update.
 *                    const Set* other: Pointer to the set whose elements will be removed.
 *      Return value: void
 * In/Out parameters: self->elements and self->len are updated.
 */
void subtractFromSet(Set* self, const Set* other)
{
    int k = 0;
    int j = 0;
    int i = 0;
    int* newself = (int*) malloc(sizeof(int) * self->len);
    while (i < self->len && k < other->len) {
        if (other->elements[k] == self->elements[i]) {
            i++;
            k++;
        } else if (other->elements[k] > self->elements[i]) {
            newself[j] = self->elements[i];
            j++;
            i++;
        } else {
            k++;
        }
    }
    while (i < self->len) {
        newself[j] = self->elements[i];
        j++;
        i++;
    }
    free(self->elements);
    self->elements = newself;
    self->len = j;
}

/*
 *     Description: Updates self by taking the union with other.
 *  Input parameters: Set* self: Pointer to the set to update.
 *                    const Set* other: Pointer to the set to union with.
 *      Return value: void
 * In/Out parameters: self->elements and self->len are updated.
 */
void unionInSet(Set* self, const Set* other)
{
    int k = 0;
    int j = 0;
    int i = 0;
    int* newself = (int*) malloc(sizeof(int) * (other->len + self->len));
    while (i < self->len && k < other->len) {
        if (other->elements[k] == self->elements[i]) {
            newself[j] = self->elements[i];
            j++;
            i++;
            k++;
        } else if (other->elements[k] > self->elements[i]) {
            newself[j] = self->elements[i];
            j++;
            i++;
        } else {
            newself[j] = other->elements[k];
            j++;
            k++;
        }
    }
    while (i < self->len) {
        newself[j] = self->elements[i];
        j++;
        i++;
    }
    while (k < other->len) {
        newself[j] = other->elements[k];
        j++;
        k++;
    }
    free(self->elements);
    self->elements = newself;
    self->len = j;
}
