#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 20
#define NUM_THREADS 10

// Thread data structure with descriptive field names
typedef struct {
    int (*sourceMatrixA)[MAX];     // First source matrix for multiplication
    int (*sourceMatrixB)[MAX];     // Second source matrix for multiplication
    int (*resultMatrix)[MAX];      // Result matrix to store product
    int startRowIndex;              // First row this thread will process
    int endRowIndex;                // Last row (exclusive) this thread will process
} MatrixThreadData;

// Global matrices using exact starter code names
int matA[MAX][MAX];
int matB[MAX][MAX];
int matSum[MAX][MAX];
int matDiff[MAX][MAX];
int matProduct[MAX][MAX];

/**
 * Fills a matrix with random values between 0 and 9
 * @param matrix The matrix to fill with random values
 */
void fillMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

/**
 * Prints a matrix with formatted output
 * @param matrix The matrix to print
 * @param label The label to display before the matrix
 */
void printMatrix(int matrix[MAX][MAX], const char* label) {
    printf("%s\n", label);
    
    // Print matrix with proper spacing for readability
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/**
 * Thread function that computes matrix multiplication for assigned rows
 * Each thread processes a subset of rows in the result matrix
 * @param arg Pointer to MatrixThreadData containing thread parameters
 */
void* matrixMultiplyThread(void* arg) {
    MatrixThreadData* data = (MatrixThreadData*)arg;
    
    // Process assigned rows
    for (int i = data->startRowIndex; i < data->endRowIndex; i++) {
        for (int j = 0; j < MAX; j++) {
            // Initialize result cell to 0
            data->resultMatrix[i][j] = 0;
            
            // Compute dot product for this cell
            for (int k = 0; k < MAX; k++) {
                data->resultMatrix[i][j] += 
                    data->sourceMatrixA[i][k] * data->sourceMatrixB[k][j];
            }
        }
    }
    
    pthread_exit(NULL);
}

/**
 * Main function - performs matrix operations using threads for multiplication
 */
int main() {
    pthread_t threads[NUM_THREADS];
    MatrixThreadData threadData[NUM_THREADS];
    int returnCode;
    
    // Initialize random number generator with seed for reproducibility
    srand(42);
    
    // Fill both input matrices with random values
    fillMatrix(matA);
    fillMatrix(matB);
    
    // Display input matrices
    printf("Input Matrices (Size: %d x %d):\n", MAX, MAX);
    printf("=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "\n\n");
    
    printMatrix(matA, "Matrix A:");
    printMatrix(matB, "Matrix B:");
    
    // Sequential computation for sum and difference
    printf("Computing sum and difference (sequential)...\n");
    
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matSum[i][j] = matA[i][j] + matB[i][j];
            matDiff[i][j] = matA[i][j] - matB[i][j];
        }
    }
    
    // Parallel computation for matrix multiplication
    printf("Computing product using %d threads (parallel)...\n\n", NUM_THREADS);
    
    // Calculate rows per thread with handling for uneven division
    int baseRowsPerThread = MAX / NUM_THREADS;
    int extraRows = MAX % NUM_THREADS;
    int currentRow = 0;
    
    // Create threads for matrix multiplication
    for (int threadId = 0; threadId < NUM_THREADS; threadId++) {
        // Setup thread data
        threadData[threadId].sourceMatrixA = matA;
        threadData[threadId].sourceMatrixB = matB;
        threadData[threadId].resultMatrix = matProduct;
        threadData[threadId].startRowIndex = currentRow;
        
        // Handle uneven row distribution
        int rowsForThisThread = baseRowsPerThread;
        if (threadId < extraRows) {
            rowsForThisThread++;
        }
        
        threadData[threadId].endRowIndex = currentRow + rowsForThisThread;
        currentRow = threadData[threadId].endRowIndex;
        
        // Create thread with error checking
        returnCode = pthread_create(&threads[threadId], 
                                   NULL, 
                                   matrixMultiplyThread, 
                                   &threadData[threadId]);
        
        if (returnCode != 0) {
            fprintf(stderr, "Error: Failed to create thread %d (code %d)\n", 
                    threadId, returnCode);
            exit(EXIT_FAILURE);
        }
    }
    
    // Wait for all threads to complete with error checking
    for (int threadId = 0; threadId < NUM_THREADS; threadId++) {
        returnCode = pthread_join(threads[threadId], NULL);
        
        if (returnCode != 0) {
            fprintf(stderr, "Error: Failed to join thread %d (code %d)\n", 
                    threadId, returnCode);
            exit(EXIT_FAILURE);
        }
    }
    
    // Display results
    printf("Result Matrices:\n");
    printf("=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "\n\n");
    
    printMatrix(matSum, "Result Matrix - Sum (A + B):");
    printMatrix(matDiff, "Result Matrix - Difference (A - B):");
    printMatrix(matProduct, "Result Matrix - Product (A × B):");
    
    // Print summary information
    printf("Matrix operations completed successfully!\n");
    printf("Matrix dimensions: %d × %d\n", MAX, MAX);
    printf("Threads used for multiplication: %d\n", NUM_THREADS);
    printf("Rows per thread: ~%d\n", MAX / NUM_THREADS);
    
    return 0;
}