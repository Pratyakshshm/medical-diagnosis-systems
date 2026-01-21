#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_SYMPTOMS 7
#define NUM_ILLNESSES 4
#define TOTAL_NODES (NUM_SYMPTOMS + NUM_ILLNESSES)

typedef enum {
    NODE_SYMPTOM,
    NODE_ILLNESS
} NodeType;

typedef struct Edge {
    int connectedNodeIndex;
    int weight;
    struct Edge* next;
} Edge;

typedef struct Node {
    char* name;
    NodeType type;
    Edge* head;
} Node;

typedef struct Graph {
    Node* nodes;
    int numNodes;
} Graph;

typedef struct HeapNode {
    int illnessIndex;
    int score;
} HeapNode;

typedef struct MaxHeap {
    HeapNode* array;
    int size;
    int capacity;
} MaxHeap;

MaxHeap* createHeap(int capacity) {
    MaxHeap* heap = (MaxHeap*)malloc(sizeof(MaxHeap));
    if (heap == NULL) {
        perror("Memory error for heap");
        exit(EXIT_FAILURE);
    }
    heap->array = (HeapNode*)malloc(capacity * sizeof(HeapNode));
    if (heap->array == NULL) {
        perror("Memory error for heap array");
        free(heap);
        exit(EXIT_FAILURE);
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swapNodes(HeapNode* a, HeapNode* b) {
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(MaxHeap* heap, int index) {
    int parent = (index - 1) / 2;
    while (index > 0 && heap->array[index].score > heap->array[parent].score) {
        swapNodes(&heap->array[index], &heap->array[parent]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

void heapifyDown(MaxHeap* heap, int index) {
    int largest = index;
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;

    if (leftChild < heap->size && heap->array[leftChild].score > heap->array[largest].score)
        largest = leftChild;
    if (rightChild < heap->size && heap->array[rightChild].score > heap->array[largest].score)
        largest = rightChild;

    if (largest != index) {
        swapNodes(&heap->array[index], &heap->array[largest]);
        heapifyDown(heap, largest);
    }
}

void insertHeap(MaxHeap* heap, int illnessIndex, int score) {
    if (heap->size == heap->capacity) {
        fprintf(stderr, "Heap is full.\n");
        return;
    }

    int i = heap->size;
    heap->array[i].illnessIndex = illnessIndex;
    heap->array[i].score = score;
    heap->size++;

    heapifyUp(heap, i);
}

HeapNode extractMax(MaxHeap* heap) {
    if (heap->size <= 0) {
        HeapNode empty = { -1, -1 };
        return empty;
    }
    if (heap->size == 1) {
        heap->size--;
        return heap->array[0];
    }

    HeapNode root = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;

    heapifyDown(heap, 0);

    return root;
}

void freeHeap(MaxHeap* heap) {
    if (heap) {
        free(heap->array);
        free(heap);
    }
}

Graph* createGraph(int numNodes) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) exit(EXIT_FAILURE);
    graph->numNodes = numNodes;
    graph->nodes = (Node*)calloc(numNodes, sizeof(Node));
    if (graph->nodes == NULL) exit(EXIT_FAILURE);
    return graph;
}

void addNode(Graph* graph, int index, const char* name, NodeType type) {
    graph->nodes[index].name = strdup(name);
    graph->nodes[index].type = type;
    graph->nodes[index].head = NULL;
}

void addEdge(Graph* graph, int srcIndex, int destIndex, int weight) {
    Edge* newEdge = (Edge*)malloc(sizeof(Edge));
    newEdge->connectedNodeIndex = destIndex;
    newEdge->weight = weight;
    newEdge->next = graph->nodes[srcIndex].head;
    graph->nodes[srcIndex].head = newEdge;
}

void freeGraph(Graph* graph) {
    if (graph) {
        for (int i = 0; i < graph->numNodes; i++) {
            free(graph->nodes[i].name);
            Edge* edge = graph->nodes[i].head;
            while (edge) {
                Edge* temp = edge;
                edge = edge->next;
                free(temp);
            }
        }
        free(graph->nodes);
        free(graph);
    }
}

int findSymptom(Graph* graph, const char* name) {
    for (int i = 0; i < NUM_SYMPTOMS; i++) {
        if (strcmp(graph->nodes[i].name, name) == 0)
            return i;
    }
    return -1;
}

void diagnose(Graph* graph, char* inputSymptoms[], int numInputSymptoms) {
    int* illnessScores = (int*)calloc(NUM_ILLNESSES, sizeof(int));

    for (int i = 0; i < numInputSymptoms; i++) {
        int symptomIndex = findSymptom(graph, inputSymptoms[i]);
        if (symptomIndex == -1) continue;

        Edge* edge = graph->nodes[symptomIndex].head;
        while (edge) {
            int illnessIndex = edge->connectedNodeIndex;
            int scoreIndex = illnessIndex - NUM_SYMPTOMS;
            illnessScores[scoreIndex] += edge->weight;
            edge = edge->next;
        }
    }

    MaxHeap* heap = createHeap(NUM_ILLNESSES);
    for (int i = 0; i < NUM_ILLNESSES; i++) {
        if (illnessScores[i] > 0) {
            int illnessGraphIndex = i + NUM_SYMPTOMS;
            insertHeap(heap, illnessGraphIndex, illnessScores[i]);
        }
    }

    printf("\n--- Possible Diagnoses (Ranked) ---\n");
    if (heap->size == 0) {
        printf("No matching diagnosis found based on input.\n");
    } else {
        int rank = 1;
        while (heap->size > 0) {
            HeapNode top = extractMax(heap);
            printf("%d. %s (Score: %d)\n", rank, graph->nodes[top.illnessIndex].name, top.score);
            rank++;
        }
    }

    free(illnessScores);
    freeHeap(heap);
}

int main() {
    Graph* graph = createGraph(TOTAL_NODES);

    addNode(graph, 0, "Fever", NODE_SYMPTOM);
    addNode(graph, 1, "Cough", NODE_SYMPTOM);
    addNode(graph, 2, "Headache", NODE_SYMPTOM);
    addNode(graph, 3, "Runny Nose", NODE_SYMPTOM);
    addNode(graph, 4, "Sneezing", NODE_SYMPTOM);
    addNode(graph, 5, "Sore Throat", NODE_SYMPTOM);
    addNode(graph, 6, "Body Aches", NODE_SYMPTOM);

    addNode(graph, 7, "Flu", NODE_ILLNESS);
    addNode(graph, 8, "Common Cold", NODE_ILLNESS);
    addNode(graph, 9, "Allergy", NODE_ILLNESS);
    addNode(graph, 10, "Strep Throat", NODE_ILLNESS);

    addEdge(graph, 0, 7, 3);
    addEdge(graph, 0, 8, 1);
    addEdge(graph, 0, 10, 2);
    addEdge(graph, 1, 7, 2);
    addEdge(graph, 1, 8, 3);
    addEdge(graph, 1, 9, 1);
    addEdge(graph, 2, 7, 2);
    addEdge(graph, 2, 8, 1);
    addEdge(graph, 3, 8, 3);
    addEdge(graph, 3, 9, 3);
    addEdge(graph, 4, 8, 2);
    addEdge(graph, 4, 9, 3);
    addEdge(graph, 5, 7, 1);
    addEdge(graph, 5, 8, 2);
    addEdge(graph, 5, 10, 4);
    addEdge(graph, 6, 7, 4);

    printf("--- Medical Diagnosis Suggester ---\n");
    printf("DISCLAIMER: This is a simple demo and not real medical advice.\n\n");
    printf("Available symptoms:\n");
    for (int i = 0; i < NUM_SYMPTOMS; i++) {
        printf("- %s\n", graph->nodes[i].name);
    }
    printf("\nEnter your symptoms one by one. Type 'done' when finished.\n\n");

    char* inputSymptoms[NUM_SYMPTOMS];
    int symptomCount = 0;
    char buffer[100];

    while (symptomCount < NUM_SYMPTOMS) {
        printf("Enter symptom: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = 0;
        if (strcmp(buffer, "done") == 0) break;
        inputSymptoms[symptomCount] = strdup(buffer);
        symptomCount++;
    }

    if (symptomCount > 0)
        diagnose(graph, inputSymptoms, symptomCount);
    else
        printf("No symptoms were entered. Exiting.\n");

    for (int i = 0; i < symptomCount; i++) free(inputSymptoms[i]);
    freeGraph(graph);

    return 0;
}
