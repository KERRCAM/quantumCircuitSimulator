/* LIBRARY IMPORTS */
#include <stdio.h>
#include <stdlib.h>

/* LOCAL IMPORTS */
#include <matrix.h>
#include <gate.h>
#include <circuit.h>
#include <omp.h>

/*--------------------------------------------------------------------------------------------------------------------*/

void testH(){

    circuit* qc = newCircuit(1, 1);
    H(qc, 0, 0);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testDepth(){

    circuit* qc = newCircuit(1, 2);
    H(qc, 0, 0);
    H(qc, 0, 1);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testQubits(){

    circuit* qc = newCircuit(2, 1);
    H(qc, 0, 0);
    H(qc, 1, 0);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testX(){

    circuit* qc = newCircuit(1, 1);
    X(qc, 0, 0);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testY(){

    circuit* qc = newCircuit(1, 1);
    Y(qc, 0, 0);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testZ(){

    circuit* qc = newCircuit(1, 2);
    H(qc, 0, 0);
    Z(qc, 0, 1);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testS(){

    circuit* qc = newCircuit(1, 2);
    H(qc, 0, 0);
    S(qc, 0, 1);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testT(){

    circuit* qc = newCircuit(1, 2);
    H(qc, 0, 0);
    T(qc, 0, 1);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testSwap(){

    circuit* qc = newCircuit(2, 2);
    H(qc, 0, 0);
    SWAP(qc, 0, 1, 1);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testCNOT(){

    circuit* qc = newCircuit(2, 2);
    H(qc, 0, 0);
    CNOT(qc, 0, 1, 1);
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testGrovers(){

    circuit* qc = newCircuit(2, 9);

    H(qc, 0, 0);
    H(qc, 1, 0);
    CZ(qc, 0, 1, 1);
    H(qc, 0, 2);
    H(qc, 1, 2);
    X(qc, 0, 3);
    X(qc, 1, 3);
    H(qc, 1, 4);
    CNOT(qc, 0, 1, 5);
    X(qc, 0, 6);
    H(qc, 1, 6);
    H(qc, 0, 7);
    X(qc, 1, 7);
    H(qc, 1, 8);

    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testMaxDepth(int n){

    circuit* qc = newCircuit(1, n);
    for (int i = 0; i < n; i++){ H(qc, 0, i);}
    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    // printCircuitMatrix(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void testMaxQubits(int n){

    // system("sudo ./ppat simulator &");
    double start = omp_get_wtime();

    circuit* qc = newCircuit(n, 1);
    for (int i = 0; i < n; i++){ H(qc, i, 0);}
    printCircuit(qc);
    executeCircuit(qc);
    // printStateVector(qc);
    // printCircuitMatrix(qc);
    // printProbabilities(qc);

    printf("Program run time (%d threads) = %lf seconds\n", omp_get_max_threads(), omp_get_wtime() - start);
    // system("sudo killall powermetrics");

    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void stressTest(int q, int d){

    system("sudo ./ppat simulator &");
    double start = omp_get_wtime();
    int flip = 0;

    circuit* qc = newCircuit(q, d);
    for (int i = 0; i < q; i++){
        for (int j = 0; j < d; j++){
            if (((i * d + j) + flip) % 4 == 0){ H(qc, i, j);}
        }
        flip += 1;
    }

    printCircuit(qc);
    executeCircuit(qc);
    // printStateVector(qc);
    // printCircuitMatrix(qc);
    // printProbabilities(qc);

    printf("Program run time (%d threads) = %lf seconds\n", omp_get_max_threads(), omp_get_wtime() - start);
    system("sudo killall powermetrics");

    printf("\n#---------------------------------------------------------------------------------------------------#\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void largeRandomCircuit(){
    circuit* qc = newCircuit(6, 6);

    H(qc, 0, 0);
    S(qc, 1, 0);
    H(qc, 2, 0);
    T(qc, 3, 0);
    H(qc, 4, 0);
    X(qc, 5, 0);
    CNOT(qc, 0, 1, 1);
    SWAP(qc, 2, 3, 1);
    T(qc, 4, 1);
    H(qc, 5, 1);
    S(qc, 0, 2);
    CZ(qc, 1, 2, 2);
    CNOT(qc, 3, 4, 2);
    Y(qc, 5, 2);
    H(qc, 0, 3);
    T(qc, 1, 3);
    Z(qc, 2, 3);
    S(qc, 3, 3);
    SWAP(qc, 4, 5, 3);
    T(qc, 0, 4);
    CNOT(qc, 1, 2, 4);
    H(qc, 3, 4);
    CZ(qc, 4, 5, 4);
    SWAP(qc, 0, 1, 5);
    S(qc, 2, 5);
    CNOT(qc, 3, 4, 5);
    Y(qc, 5, 5);

    printCircuit(qc);
    executeCircuit(qc);
    printStateVector(qc);
    printProbabilities(qc);
    printf("\n#---------------------------------------------------------------------------------------------------#\n");
}

/*--------------------------------------------------------------------------------------------------------------------*/

int main(){

    initBaseGates();

    // testH();
    // testDepth();
    // testQubits();
    // testX();
    // testY();
    // testZ();
    // testS();
    // testT();
    // testSwap();
    // testCNOT();
    // testGrovers();
    // testMaxDepth(2000);
    // testMaxQubits(31);
    // largeRandomCircuit();

    // stressTest(17, 15);
    // stressTest(18, 15);
    // stressTest(19, 15);
    // stressTest(20, 15);
    // stressTest(21, 15);
    // stressTest(22, 15);
    // stressTest(23, 15);
    // stressTest(24, 15);
    // stressTest(25, 15);
    // stressTest(26, 15);

    // stressTest(25, 1);
    // stressTest(25, 2);
    // stressTest(25, 3);
    // stressTest(25, 4);
    // stressTest(25, 5);
    // stressTest(25, 6);
    // stressTest(25, 7);
    // stressTest(25, 8);
    // stressTest(25, 9);
    // stressTest(25, 10);

    // stressTest(14, 14);

    return 0;

}

/*--------------------------------------------------------------------------------------------------------------------*/
