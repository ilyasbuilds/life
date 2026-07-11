/* Game of Life
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "twoD.h"


/** This finds the approximate center of the pattern
 * @param inputFileName The file that has the initial pattern
 * @paaram center, the pointer to the center array passed to the function
 * @return array with two elements for the center coordinate 
 *
 */
void findCenter(char *inputFileName, int* center){
    FILE *input = fopen(inputFileName, "r"); //Pointer to input file
    //Checks if the input file is valid
    if (!input) {
        printf("Unable to open input file: %s\n", inputFileName);
    }
    char line[10000]; //Temp variable for holding a char from the input file
    int length = 0; //Holds the length of the input file
    int width = 0; //Holds the width of the input file
    int tempLength = 0; //Holds the length to be compared with
    //Reads in line if valid and finds the center
    while(fgets(line, 10000, input)!= NULL) {
    /*Loop Invariant 1:
     *-The line will always be valid and written into line[]
     *-Temp Length is equal to 0
     */
        for(int i = 0; i < 10000; i++){
        /*Loop Invariant 2:
         *-i will always be less than 10000
         */
            //Checks if the character in the string is valid
            if(line[i] == 'x' || line[i] == 'o'){
                tempLength++;
            }
        }
        //Checks to see if tempLength is the max length
        if(tempLength > length){
            length = tempLength;
            tempLength = 0;
        }
        width++;
        tempLength = 0;
    }
    fclose(input); //Closes the file
    center[0] = length/2; //Sets the center array
    center[1] = width/2;
}

/** This initializes the first grid at the approximate center
 * @param nc Number of columns
 * @param nr Number of rows
 * @param gridA 2D array that holds the initial generation to be printed
 * @param gridB Array to be zeroed
 * @param gridC Array to be zeroed
 * @param inputFileName The file that has the initial pattern
 * @return void 
 *
 */
void initGrid(int nr, int nc, char *inputFileName, int** gridA, int** gridB, int** gridC){
    int center[] = {0,0}; //Center of the pattern to be passed to findCenter 

    findCenter(inputFileName, center); //Find the center and set it to the array
    
    //Sets all the arrays to zero
    for(int i = 0; i < nr; i++){
    /*Loop Invariant 3:
     *-i is between [0, nr)
     */
        for(int j = 0; j < nc; j++){
        /*Loop Invariant 4:
         *-j is between [0, nc)
         */
            gridA[i][j] = 0;
            gridB[i][j] = 0;
            gridC[i][j] = 0;
        }
    }
    
    FILE *input = fopen(inputFileName, "r"); //This points to the beginning of the file
    char strline[nc/2]; //This sets the line to be read
    int row = nr/2; //This centers the row where to start adding
    int column = nc/2; //This centers the col where to start adding
    //This reads the line and adds it to the array 
    while(fgets(strline, nc/2, input) != NULL){
    /*Loop Invariant 5:
     *-Line has been read and is not empty
     */
        //This chooses whether to add a 1 or 0
        for(int i = 0; i < nc/2; i++){
        /*Loop Invariant 6:
         *-i is between [0, nc/2)
         */    
            //Adds 1 if x
            if(strline[i] == 'x'){
                gridA[row][column] = 1;
                column++;
            }
            //Adds 0 if o
            else{
                gridA[row][column] = 0;
                column++;
            }
        }
        row++;
        column = nc/2;
    }
    fclose(input);//Close the file
}

/** Prints a generation
 * @param nr Number of rows
 * @param nc Number of columns
 * @param arr 2D array that holds the generation to be printed
 * @return void 
 *
 */
void printGeneration(int nr, int nc, int** arr){
    for(int r = 0; r < nr; r++){
    /*Loop Invariant 6:
     *-r is between [0,nr]
     *-Array is ready to be printed
     */
        for(int c = 0; c < nc; c++){
        /*Loop Invariant 7:
         *-c is between [0, c)
         */
            if(arr[r][c] == 0){
            printf(" ");
            }
            else{
            printf("x");
            }
        }
        printf("\n");
    }
}   

/** Checks if a given organism is alive.
 * @param neighborCount the number of alive neighbors the organism has
 * @return 0 if dead, 1 if born, 2 if survived
 *
 */
int isAlive(unsigned int neighborCount){
    //Kills celss if destined to die
    if(neighborCount==0 || neighborCount==1 || neighborCount==4 || neighborCount==6 \
    || neighborCount==7 || neighborCount==8 || neighborCount==5){
        return 0;
    }
    //Births cell into holy world if destined to live
    if(neighborCount==3){
        return 1;
    }
    //Continues insignficant life and survives
    return 2;
}

/** Sets up the next generation in the new array.
 * @param nr Number of rows in the array
 * @param nc Number of columns in the array 
 * @param old The array of the previous state
 * @param new The array of the next state
 * @returs void
 *
 */
void playOne(unsigned int nr, unsigned int nc, int** old, int** new){
    //This stores the number of alive neighbors.
    int aliveNeighbors = 0;
    //This stores the result of isAlive
    int state = 0;
    //Loops through the array deciding who dies
    for(int r = 0; r < nr; r++){
    /*Loop Invariant 8:
     *aliveNeighbors is 0
     */
        for(int c = 0; c < nc; c++){
        /*Loop Invariant 9:
         *aliveNeighbors is 0
         */
            //Top left corner
            if(r==0 && c==0){  
                aliveNeighbors += old[r][c+1];
                aliveNeighbors += old[r+1][c];
                aliveNeighbors += old[r+1][c+1];
            }
            //Top right corner
            else if(r==0 && c==nc-1){
                aliveNeighbors += old[r][c-1];
                aliveNeighbors += old[r+1][c-1];
                aliveNeighbors += old[r+1][c];
            }
            //Bottom left corner
            else if(r==nr-1 && c==0){
                aliveNeighbors += old[r-1][c];
                aliveNeighbors += old[r-1][c+1];
                aliveNeighbors += old[r][c+1];
            }   
            //Botom right corner
            else if(r==nr-1 && c==nc-1){
                aliveNeighbors += old[r][c-1];
                aliveNeighbors += old[r-1][c];
                aliveNeighbors += old[r-1][c-1];
            }
            //Top row
            else if(r==0 && c!=0 && c!=nc-1){
                aliveNeighbors += old[r][c-1];
                aliveNeighbors += old[r][c+1];
                aliveNeighbors += old[r+1][c-1];  
                aliveNeighbors += old[r+1][c];
                aliveNeighbors += old[r+1][c+1];
            }
            //Bottom row
            else if(r==nr-1 && c!= nc-1 && c!=0){
                aliveNeighbors += old[r][c-1];
                aliveNeighbors += old[r][c+1];
                aliveNeighbors += old[r-1][c-1];  
                aliveNeighbors += old[r-1][c];
                aliveNeighbors += old[r-1][c+1];
            }
            //Right column
            else if(c==0 && r!= 0 && r != nr-1){
                aliveNeighbors += old[r][c+1];
                aliveNeighbors += old[r-1][c];
                aliveNeighbors += old[r-1][c+1];  
                aliveNeighbors += old[r+1][c];
                aliveNeighbors += old[r+1][c+1];
            }
            //Left column
            else if(c==nc-1 && r!=0 && r != nr-1){
                aliveNeighbors += old[r][c-1];
                aliveNeighbors += old[r-1][c];
                aliveNeighbors += old[r-1][c-1];  
                aliveNeighbors += old[r+1][c];
                aliveNeighbors += old[r+1][c-1];
            }
            //The middle ones
            else{
                aliveNeighbors += old[r-1][c];
                aliveNeighbors += old[r-1][c-1];
                aliveNeighbors += old[r-1][c+1];
                aliveNeighbors += old[r][c-1];  
                aliveNeighbors += old[r][c+1];
                aliveNeighbors += old[r+1][c];
                aliveNeighbors += old[r+1][c-1];  
                aliveNeighbors += old[r+1][c+1]; 
            }
            
            state = isAlive(aliveNeighbors);
            //Survive useless existence case
            if(state == 2){
                new[r][c] = old[r][c];
            }
            else{
                new[r][c] = state;
            }
            aliveNeighbors = 0;
        }
    }
}

/** Main function.
 * @param argc Number of words on the command line.
 * @param argv Array of pointers to character strings containing the
 *    words on the command line.
 * @return 0 if success, 1 if invalid command line or unable to open file.
 *
 */
int main(int argc, char **argv) {
    printf("Game of Life\n");

    char *inputFileName; // Name of file containing initial grid
    int nrows; // Number of rows in the grid
    int ncolumns; // Number of columns in the grid
    int gens; // Number of generations to produce
    int print = 0; // 1 if user wants to print each generation, 0 if not
    int pause = 0; // 1 if user wants to pause after each generation, 0 if not
    int **gridA; // A 2D array to hold the pattern
    int **gridB; // Holds the next iteration of the pattern
    int **gridC; //Intermediate to cycle to the next generation

    // See if there are the right number of arguments on the command line
    if ((argc < 5) || (argc > 7)) {
        // If not, tell the user what to enter.
        printf("Usage:\n");
        printf("  ./life rows columns generations inputFile [print] [pause]\n");
        return -1;
    }

    /* Save the command-line arguments.
       Also need to check if print and/or pause arguments were entered,
       and if so, what they were.
       A switch statement might be handy here.
    */
    nrows = atoi(argv[1]); // Convert from character string to integer.
    ncolumns = atoi(argv[2]);//Number of columns
    gens = atoi(argv[3]); //Generations to loop through
    inputFileName = argv[4]; //File that has the pattern
    //Checks if print was added
    if(argc >= 6){
        if(strcmp(argv[5], "y") == 0){
            print = 1;
            printf("%i\n", print);
        }
    }
    //Checks if pause was added
    if(argc >= 7){
        if(strcmp(argv[6], "y") == 0){
            pause = 1;
            printf("%i\n", pause);
        }
    }
    //Arrays to be cycled through
    gridA = make2Dint(nrows, ncolumns);
    gridB = make2Dint(nrows, ncolumns);
    gridC = make2Dint(nrows, ncolumns);
    //Checks if the array creation succeeded
    if(gridA == NULL || gridB == NULL || gridC == NULL){
        printf("\n Could not initialize one of the grids\n");
        return -1;
    }
    
    //Initializeds the arrays
    initGrid(nrows, ncolumns, inputFileName, gridA, gridB, gridC);
    int **old, **new; //Pointers to the arrays to be held 
    for(int gen = 0; gen < gens; gen++){
    /*Loop Invariant 10:
     *-old is the past generation
     *-new is the generation to be made
     */
        //Checks what arrays to use based on the generation
        if(gen%3 == 0){
            old = gridA;
            new = gridB;
        }
        else if((gen-1)%3 == 0){
            old = gridB;
            new = gridC;
        }
        else{
            old = gridC;
            new= gridA;
        }
        //Increments the game by one
        playOne(nrows, ncolumns, old, new); 
        
        //If print is selected all generations are printed
        if(print == 1){
            printGeneration(nrows, ncolumns, new);
        }
        else if(gen == gens -1){
            printGeneration(nrows, ncolumns, new);
        }
        
        //If pause is selected keyboard input 
        if(pause == 1){
            getchar();
        }

    }

    
    return 0;
}














