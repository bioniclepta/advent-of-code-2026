from collections import Counter
from math import prod
from pathlib import Path

NUM_IDS_TO_MUL = 3

def read_inputs_to_list(file_path: Path) -> list[int]:
  with open(file_path) as input_file:
    id_strs: list[str] = input_file.read().split('\n')
    ids: list[int] = [int(id) for id in id_strs if id.isdigit()]
    return ids
def main():
  ids: list[int] = read_inputs_to_list(Path(Path.cwd() / "ids.txt"))
  id_counts: dict[int, int] = Counter(ids)
  occurences: list[tuple[int, int]] = id_counts.most_common()
  most_common: list[int] = [val[0] for val in occurences[0:NUM_IDS_TO_MUL]]
  most_common_mul: int = prod(most_common)

  least_common: list[int] = [val[0] for val in occurences[-NUM_IDS_TO_MUL:]]
  least_common_mul: int = prod(least_common)
  print(f"Most common product is {most_common_mul}")
  print(f"Least common product is {least_common_mul}")
