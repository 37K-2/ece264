// ***
// *** You MUST modify this file
// ***

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h> 
#include <string.h> 

void eliminate(int n, int k)
{
  // allocate an array of n elements
  int * arr = malloc(sizeof(* arr) * n);
  // check whether memory allocation succeeds.
  // if allocation fails, stop
  if (arr == NULL)
    {
      fprintf(stderr, "malloc fail\n");
      return;
    }
  // initialize all elements
  // You may initialize the elements to a number of your choice (e.g., 0)

  int index; // index to loop through the array
  int counter = 0; // set the counter to be 0 to start off
  int remaining = n; // number of remaining players
  int winner = -1; // assume winner isnt there

  for(index = 0; index < n; index++){
    arr[index] = 0; // set everything in the array to 0
  }
  
  // counting to k,
  // mark the eliminated element; you choose the mark (e.g., 1)
  // print the index of the marked element
  // repeat until only one element is unmarked

  while(remaining > 1){ // making sure there is no winner
    for(index = 0; index < n; index++) {
      if(arr[index] == 0){ // making sure that the person is actually in the game
        counter++; // add 1 to the counter
      }
      if((counter % k == 0) && (arr[index] == 0)) { // if the counter is divisible by k and isnt eliminated, then person is out 
        arr[index] = 1; // marked as lost
        printf("%d\n", index); // add 1 due to zero-based indexing in C
        remaining -= 1; // subtract 1 from remaining
        counter = 0; // reset counter back to 0
      }
    }
  }

  // print the last remaining index
  for(index = 0; index < n; index++){
    if (arr[index] == 0){ // only the winner would have 0 in the array
      winner = index;
    }
  }
  printf("%d\n", winner);


  // release the memory of the array
  free (arr);
}

