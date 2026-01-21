
# Medical Diagnosis Recommendation Systems

A graph-based medical diagnosis suggester implemented in C that maps user symptoms to possible illnesses and ranks them based on relevance.

## Features
- Graph representation using adjacency lists
- Weighted symptom–illness relationships
- Max Heap (priority queue) for ranked diagnosis output
- Interactive command-line input
- Efficient and modular design

## Data Structures Used
- Graph (Adjacency List)
- Max Heap
- Structs and Enums
- Dynamic Memory Allocation

## How It Works
1. Symptoms and illnesses are represented as nodes in a graph
2. Weighted edges represent symptom relevance to illnesses
3. User inputs symptoms via CLI
4. Scores are calculated using graph traversal
5. Diagnoses are ranked using a Max Heap

## How to Run
```bash
gcc main.c -o diagnosis
./diagnosis
