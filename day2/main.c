#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


char sequence[] = {'r','o','y','g','b','v'};
char *finding_str = "roygbv";

int index_of_char_in_seq(char c) {
  char *e = strchr(finding_str, c);
  int ind = (int)(e - finding_str);
  return ind;
}

int positions_to_move(char current_char, char instruction_char) {
  if (instruction_char == '\n') {return 0;}
  // Checks if the two characters are the same, if so, then it requires a loop
  if (current_char == instruction_char) {
    return 6;
  }
  int current_index = index_of_char_in_seq(current_char);
  int inst_index = index_of_char_in_seq(instruction_char);
  int difference = inst_index - current_index;
  if (difference < 0) {
    difference = 6 + difference;
  }
  //printf("%c (%d) -- %c (%d)  [%d]\n", current_char, current_index, instruction_char, inst_index, difference);
  return difference;
}

int next_best_move(char current_char, int moves) {
  int current_index = index_of_char_in_seq(current_char);
  int best_index = current_index + moves;
  if (best_index >= 6) {
    best_index -= 6;
  }
  return best_index;
}

void task1(char *input_file) {
  // Opens the file
  FILE *file = fopen(input_file, "r");
  int x;
  int seq_position = 0;
  int dist = 0;
  // Scans through the inputs character by character
  while (( x = fgetc(file)) != EOF) {
    // Type cast x to a char to pass into functions
    char current_char = (char)x;
    if (current_char == '\n') {
      continue;
    }
    int moves = positions_to_move(sequence[seq_position], current_char);
    printf("Current char [%c] | Instruction [%c] | Moves %d\n", sequence[seq_position], current_char, moves);
    dist += moves;
    while ((seq_position + moves) >= 6) {
      seq_position -= 6;
    }
    seq_position += moves;
  }
  printf("Total Distance Moved: %d", dist);
  // Closes the file once it is done
  fclose(file);
}

void task2(char *input_file) {
  // Opens the file
  FILE *file = fopen(input_file, "r");
  int x;
  int seq_position = 0;
  int dist = 0;

  // Store the number of signals read
  // A really janky dictionary
  int seq_count[] = {0, 0, 0, 0, 0, 0};
  int num_chars = 0;
  // Scans through the inputs character by character
  while (( x = fgetc(file)) != EOF) {
    // Type cast x to a char to pass into functions
    char current_char = (char)x;
    if (current_char == '\n') {
      continue;
    }
    // Count the number of occurences of each character
    int char_index = index_of_char_in_seq(current_char);
    seq_count[char_index] += 1;
    num_chars += 1;
  }
  int best_moves = 6;
  while (num_chars > 0) {
    char seq_char = sequence[seq_position];
    int best_index = next_best_move(seq_char, best_moves);
    while (seq_count[best_index] == 0) {
      best_moves -= 1;
      best_index = next_best_move(seq_char, best_moves);
    }
    seq_count[best_index] -= 1;
    seq_position += best_moves;
    if (seq_position >= 6) {
      seq_position -= 6;
    }
    dist += best_moves;
    best_moves = 6;
    num_chars -= 1;
  }
  printf("Total Distance Moved: %d", dist);
  // Closes the file once it is done
  fclose(file);
}

int main(int argc, char *argv[])
{
  char *input_file = NULL;
  bool longest = false;
  // Checks if there was any arguments provided
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-f") == 0) {
      if (i + 1 < argc) {
        input_file = argv[++i];
      }
    }
    if (strcmp(argv[i], "--longest")) {
      longest = true;
    }
  }
  if (input_file == NULL) {
    printf("File should be passed with -f flag");
    return EXIT_FAILURE;
  }
  if (longest == false) {
    task1(input_file);
  } else {
    task2(input_file);
  }
  return EXIT_SUCCESS;
}
