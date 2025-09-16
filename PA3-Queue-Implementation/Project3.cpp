/* 
 * =============================================================== 
 * 
 *     Filename:  Project3.cpp
 * 
 * Description:  Implementation of UTQueue functions  
 * 
 *      Created:  02/23/2025 
 *          EID:  pk23377 
 *         Email:  pkrishnan@utexas.edu 
 *        Author:  Pranav Krishnan
 *    Provenance:  I certify that all code contained herein is mine  
 *                 alone except where otherwise noted. 
 * 
 * ================================================================ 
 */

/**
 * NAME: Pranav Krishnan
 * EID: pk23377
 * Spring 2025
 * Speight
 */

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h> 
#include <stdlib.h>
#include "UTQueue.h"

/*
 * ALREADY DONE FOR YOU
 * Prints the passed in queue to make it easy to visualize.
 */
void utqueueprint(UTQueue *src) {
  printf("[");
  for (int i = 0; i < src->size - 1; i++){
    printf("%d, ", src->data[i]);
  }
  printf("%d]\n", src->data[src->size - 1]);
}

/*
 * Allocates a UTQueue on the heap and initializes it with given elements.
 * 
 * Input parameters:
 *   const int *src: Pointer to an array of integers.
 *   int n: Number of elements in the array.
 * 
 * Return value:
 *   UTQueue * - Pointer to the newly created queue.
 */

UTQueue *utqueuedup(const int *src, int n) { 
    UTQueue *queue_ptr = (UTQueue *)malloc(sizeof(UTQueue));
    // Checking if malloc failed
    if (!queue_ptr) {
      fprintf(stderr, "Error: Memory allocation failed for UTQueue struct\n");
      return NULL;
    }
    // Creating the data array
    int *temp_arr = (int *)malloc(sizeof(int) * n);
    if (!temp_arr) {
        fprintf(stderr, "Error: Memory allocation failed for UTQueue data\n");
        free(queue_ptr);
        return NULL;
    }
    // Filling the temp_arr
    for (int i = 0; i < n; i++) {
        temp_arr[i] = src[i];
    }
    // Loading in values to the struct 
    queue_ptr->data = temp_arr; 
    queue_ptr->size = n;
    return queue_ptr;
}

/*
 * Free all memory associated with the given UTQueue.
 */
void utqueuefree(UTQueue *self) {
  // Frees data then struct
  if (self) {
    if (self->data) {  
      free(self->data);
      self->data = NULL;
    }
    free(self);
    self = NULL;
  }
}
/*
 * Push (enqueue) an integer "value" into the queue.
 * Input parameters:
 *   UTQueue *src: Pointer to the struct.
 *   int value: Integer to be enqueded.
 * 
 * Return value:
 *   UTQueue *: Pointer to the updated enqueued.
 */
UTQueue *utqueuepush(UTQueue *src, int value) { 
    src->size += 1;
    // Reallocating memory for the push
    int *temp_arr = (int *)realloc(src->data, sizeof(int) * src->size);
    if (!temp_arr) {
        fprintf(stderr, "Error: Memory allocation failed in utqueuepush\n");
        src->size--;
        return NULL;
    }
    // Storing new value 
    src->data = temp_arr;
    src->data[src->size - 1] = value; 
    
    return src;
}

/*
 * Pop (dequeue) an element from the queue
 *
 * Input parameters:
 *   UTQueue *src: Pointer to the UTQueue struct.
 *
 * Return value:
 *   int: The value that was popped.
 */
int utqueuepop(UTQueue *src) {
  assert(src != NULL);
  // Change assertion to fail only if src has 0 elements
  assert(src->size > 0);
  // Popping value and saving it
  int popped = src->data[0];
  
 for (int i = 0; i < src->size - 1; i++) {
        src->data[i] = src->data[i + 1];
    }

    src->size -= 1;

  // Reallocating memory and changing the data  
  if (src->size > 0) { 
    int *temp_arr = (int *)realloc(src->data, sizeof(int) * src->size);
    if (temp_arr) {
      src->data = temp_arr;
    } else {
      fprintf(stderr, "Error: Memory allocation failed in utqueuepop\n");
      src->size++;
    }
  } else { 
    free(src->data);
    src->data = NULL; 
  }
  return popped;
}

/*
 * Reverses the queue in src.
 * Input parameters:
 *   UTQueue *src: Pointer to the source queue.
 *
 * Return value:
 *   UTQueue *: Updated Pointer to the source queue.
 */
UTQueue *utqueuerev(UTQueue *src) { 
  int j = src->size - 1;
  int temp = 0;
  // Reversing the queue
  for (int i = 0; i < src->size / 2; i++) {
    temp = src->data[i];
    src->data[i] = src->data[j];
    src->data[j] = temp;
    j--;
  }
  return src; 
  }


/*
 * combines the elements of UTQueues dst and src INTO dst.
 * Input parameters:
 *   UTQueue *dst: Pointer to the destination queue.
 *   UTQueue *src: Pointer to the source queue.
 *
 * Return value:
 *   UTQueue *: Pointer to the updated dst queue.
 */
UTQueue *utqueuecombine(UTQueue *dst, UTQueue *src) {
  // Asserting src and dst are non Null
  
  int *newarr = (int *)malloc(
    sizeof(int) * (dst->size + src->size)
    );
  if (!newarr) {
    fprintf(stderr, "Error: Memory allocation failed in utqueuecombine\n");
    return NULL;
  }
  // Combining the arrays
  for (int i = 0; i < (dst->size + src->size); i++) {
    if (i < dst->size) {
      newarr[i] = dst->data[i];
    } else {
      newarr[i] = src->data[i-dst->size];
    }
    
  }
  // Freeing to prevent memory leak
  free(dst->data);
  dst->data = newarr;

  dst->size = dst->size + src->size;
  
  utqueuefree(src);
  return dst; 
  }

/*
 * Swap the two queues.
 * Input parameters:
 *   UTQueue *q1: Pointer to the first queue.
 *   UTQueue *q2: Pointer to the second queue.
 *
 * Return value:
 *   None.
 */
void utqueueswap(UTQueue *q1, UTQueue *q2) {
  // Swap Logic
  int temp_size = q1->size;
  int *temp_arr= q1->data;
  q1->size = q2->size;
  q1->data = q2->data;
  q2->size = temp_size;
  q2->data = temp_arr;

}

/*
 * Copy values from src array into dst.
 * Input parameters:
 *   UTQueue *dst: Pointer to the destination.
 *   const int *src: Pointer to the source array.
 *   int n: Number of elements in the source array.
 *
 * Return value:
 *   UTQueue * - Pointer to the new dst.
 */
UTQueue *utqueuecpy(UTQueue *dst, const int *src, int n) { 
  // For loop to copy queue into dst 
  for (int i = 0; i < dst->size; i++) {
    // Incase n is less than dst->size
    if (i < n) {
        dst->data[i] = *(src + i);
    } else {
      break;
    }
  }
  return dst;
}


