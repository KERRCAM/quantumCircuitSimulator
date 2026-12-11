/* LIBRARY IMPORTS */
#include <stdlib.h>
#include <complex.h>
#include <unistd.h>

/* LOCAL IMPORTS */
#include <circuit.h>
#include <gate.h>

/*--------------------------------------------------------------------------------------------------------------------*/

const char* gateStrings[] = {

    " TG ",     /* int value =-1 */
    " I  ",     /* int value = 0 */
    " H  ",     /* int value = 1 */
    " X  ",     /* int value = 2 */
    " Y  ",     /* int value = 3 */
    " Z  ",     /* int value = 4 */
    " S  ",     /* int value = 5 */
    " T  ",     /* int value = 6 */
    " SP ",     /* int value = 7 */
    " CX ",     /* int value = 8 */
    " CZ ",     /* int value = 9 */

};

/*--------------------------------------------------------------------------------------------------------------------*/

circuit* newCircuit(short int noq, short int depth){

    /* Memory allocation */
    circuit* c = calloc(1, sizeof(*c));

    /* Initialising attributes */
    c->noq = noq;
    c->depth = depth;
    c->gates = calloc(1, sizeof(gate) * noq * depth);
    c->stateVector = NULL;

    return c;

}

/*--------------------------------------------------------------------------------------------------------------------*/

void H(circuit* c, int qubit, int depth){

    if (qubit > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int index = qubit * c->depth + depth;
    if (c->gates[index].tag == 0){ c->gates[index] = newGate(H_GATE, index, -1);}
    else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void X(circuit* c, int qubit, int depth){

    if (qubit > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int index = qubit * c->depth + depth;
    if (c->gates[index].tag == 0){ c->gates[index] = newGate(X_GATE, index, -1);}
    else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void Y(circuit* c, int qubit, int depth){

    if (qubit > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int index = qubit * c->depth + depth;
    if (c->gates[index].tag == 0){ c->gates[index] = newGate(Y_GATE, index, -1);}
    else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void Z(circuit* c, int qubit, int depth){

    if (qubit > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int index = qubit * c->depth + depth;
    if (c->gates[index].tag == 0){ c->gates[index] = newGate(Z_GATE, index, -1);}
    else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void S(circuit* c, int qubit, int depth){

    if (qubit > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int index = qubit * c->depth + depth;
    if (c->gates[index].tag == 0){ c->gates[index] = newGate(S_GATE, index, -1);}
    else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void T(circuit* c, int qubit, int depth){

    if (qubit > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int index = qubit * c->depth + depth;
    if (c->gates[index].tag == 0){ c->gates[index] = newGate(T_GATE, index, -1);}
    else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void SWAP(circuit* c, int control, int target, int depth){

    if (control > c->noq || target > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int controlIndex = control * c->depth + depth;
    int targetIndex = target * c->depth + depth;
    if (c->gates[controlIndex].tag == 0 && c->gates[targetIndex].tag == 0){
        c->gates[controlIndex] = newGate(SWAP_GATE, controlIndex, targetIndex);
        c->gates[targetIndex] = newGate(-1, -1, -1);
    } else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void CNOT(circuit* c, int control, int target, int depth){

    if (control > c->noq || target > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int controlIndex = control * c->depth + depth;
    int targetIndex = target * c->depth + depth;
    if (c->gates[controlIndex].tag == 0 && c->gates[targetIndex].tag == 0){
        c->gates[controlIndex] = newGate(CNOT_GATE, controlIndex, targetIndex);
        c->gates[targetIndex] = newGate(-1, -1, -1);
    } else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void CZ(circuit* c, int control, int target, int depth){

    if (control > c->noq || target > c->noq){ printf("WARNING: Qubit index outside of range of circuit\n"); return;}
    if (depth > c->depth){ printf("WARNING: Depth index outside of range of circuit\n"); return;}

    int controlIndex = control * c->depth + depth;
    int targetIndex = target * c->depth + depth;
    if (c->gates[controlIndex].tag == 0 && c->gates[targetIndex].tag == 0){
        c->gates[controlIndex] = newGate(CZ_GATE, controlIndex, targetIndex);
        c->gates[targetIndex] = newGate(-1, -1, -1);
    } else { printf("WARNING: Already assigned a gate to this position\n");}

}

/*--------------------------------------------------------------------------------------------------------------------*/

void applyGate(circuit* c, const int* qubits, const matrix* gateMatrix){

    int k = 1; if (gateMatrix->w == 4){ k = 2;}
    int totalStates = 1 << c->noq;

    int targetMask = 0;
    for (int i = 0; i < k; i++) { targetMask |= (1 << qubits[i]);}

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < totalStates; i++){

        if ((i & targetMask) != 0) { continue;}

        /* Size determined by largest in use gate, 2^k -> 16 leaves room for up to 4 qubit gates */
        int indicies[16];
        float complex amplitudes[16];

        for (int j = 0; j < gateMatrix->w; j++) {
            int offset = 0;
            for (int bitPos = 0; bitPos < k; bitPos++){
                if ((j >> (k - 1 - bitPos)) & 1){ offset |= (1 << qubits[bitPos]);}
            }
            indicies[j] = i | offset;
            amplitudes[j] = c->stateVector->mat[indicies[j]];
        }

        for (int j = 0; j < gateMatrix->w; j++){
            float complex sum = 0.0f + 0.0f * I;
            for (int col = 0; col < gateMatrix->w; col++){ sum += gateMatrix->mat[j * gateMatrix->w + col] * amplitudes[col];}
            c->stateVector->mat[indicies[j]] = sum;
        }

    }

}

/*--------------------------------------------------------------------------------------------------------------------*/

/* Qubit-wise multiplication version */
void executeCircuit(circuit* c){

    int totalStates = 1 << c->noq;
    c->stateVector = newMatrix(totalStates, 1);
    c->stateVector->mat[0] = 1.0f + 0.0f * I;

    for (int d = 0; d < c->depth; d++){

        for (int q = c->noq - 1; q >= 0; q--){

            gate currGate = c->gates[q * c->depth + d];
            if (currGate.tag == I_GATE || currGate.tag == -1){ continue;}
            matrix* gateMatrix = getGate(currGate.tag);

            if (gateMatrix->w == 2){
                int target[1] = {q};
                applyGate(c, target, gateMatrix);
            } else if (gateMatrix->w == 4){
                int controlQubit = q;
                int targetQubit  = currGate.q1 / c->depth;
                int targets[2] = {targetQubit, controlQubit};
                applyGate(c, targets, gateMatrix);
            }

        }

    }

}

/*--------------------------------------------------------------------------------------------------------------------*/

/* Layer by layer version */
// void executeCircuit(circuit* c){

//     int totalStates = 1 << c->noq;
//     c->stateVector = newMatrix(totalStates, 1);
//     c->stateVector->mat[0] = 1.0f + 0.0f * I;

//     for (int d = 0; d < c->depth; d++){
//         sleep(1);
//         matrix* layer = NULL;
//         int layerAlloc = 0;

//         for (int q = c->noq - 1; q >= 0; q--){
//             if (c->gates[q * c->depth + d].tag != -1){
//                 if (layer == NULL){ layer = getGate(c->gates[q * c->depth + d].tag); layerAlloc = 0;}
//                 else {
//                     matrix* oldLayer = layer;
//                     layer = tensorProduct(oldLayer, getGate(c->gates[q * c->depth + d].tag));
//                     if (layerAlloc){ deleteMatrix(oldLayer);}
//                     layerAlloc = 1;
//                 }
//             }
//         }

//         matrix* oldStateVector = c->stateVector;
//         c->stateVector = matrixMult(layer, c->stateVector);
//         deleteMatrix(oldStateVector);
//         if (layerAlloc){ deleteMatrix(layer);}

//     }

// }

/*--------------------------------------------------------------------------------------------------------------------*/

/* Full circuit matrix version */
// void executeCircuit(circuit* c){

//     int totalStates = 1 << c->noq;
//     c->stateVector = newMatrix(totalStates, 1);
//     c->stateVector->mat[0] = 1.0f + 0.0f * I;

//     matrix* cr = NULL;

//     for (int d = c->depth - 1; d >= 0; d--){

//         matrix* layer = NULL;
//         int layerAlloc = 0;

//         for (int q = c->noq - 1; q >= 0; q--){
//             if (c->gates[q * c->depth + d].tag != -1){
//                 if (layer == NULL){ layer = getGate(c->gates[q * c->depth + d].tag);}
//                 else {
//                     matrix* oldLayer = layer;
//                     layer = tensorProduct(oldLayer, getGate(c->gates[q * c->depth + d].tag));
//                     if (layerAlloc){ deleteMatrix(oldLayer);}
//                     layerAlloc = 1;
//                 }
//             }
//         }

//         if (d == c->depth - 1){ cr = layer;}
//         else {
//             matrix* oldCr = cr;
//             cr = matrixMult(oldCr, layer);
//             deleteMatrix(oldCr);
//             if (layerAlloc){ deleteMatrix(layer);}
//         }

//     }

//     c->stateVector = matrixMult(cr, c->stateVector);
//     c->circuitMatrix = cr;

// }

/*--------------------------------------------------------------------------------------------------------------------*/

void printCircuit(circuit* c){

    printf("CIRCUIT DIAGRAM:\n");

    for (int q = 0; q < c->noq; q++){
        printf("q%d: --", q);
        for (int d = 0; d < c->depth; d++){
            printf("%s--", gateStrings[c->gates[q * c->depth + d].tag + 1]);
        }
        printf("\n");
    }

    printf("\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void printStateVector(circuit* c){

    printf("STATE VECTOR:\n");
    printMatrix(c->stateVector);
    printf("\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void printCircuitMatrix(circuit* c){

    printf("CIRCUIT MATRIX:\n");
    printMatrix(c->circuitMatrix);
    printf("\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void printProbabilities(circuit* c){

    printf("STATE PROBABILITIES:\n");
    for (int i = 0; i < c->stateVector->h; i++){
        complex double p = cpow(cabs((c->stateVector->mat[i])), 2.0);
        printf("|%d>: %f %+fi\n", i, creal(p), cimag(p));
    }

    printf("\n");

}

/*--------------------------------------------------------------------------------------------------------------------*/

void printMeasurementResult(circuit* c){

    /* Loop for measurement gates and change sv accordingly */

}

/*--------------------------------------------------------------------------------------------------------------------*/
