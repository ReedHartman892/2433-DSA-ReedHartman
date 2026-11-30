// Reed Hartman
// CMPS 2433
// Catherine Stringfellow
// Program 4 Assignment

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

#define DEBUG false

// Function prototypes
void printGraph(ofstream& outfile, string* names, int** graph, int N);
/* Purpose: prints the graph out into the outfile
   Receives: outfile address, dynamic allocation pointers for the graph in question.
   Returns: no return value
*/

void findIntroductions(ofstream& outfile, string* names, int** graph, int N);
/* Purpose: finds introductions between friends in the aquantice graph.
   Receives: outfile address, dynamic allocation pointers for the graph in question.
   Returns: no return value
*/

void openFiles(ifstream& infile, ofstream& outfile);
/* Purpose: prompts which input/output files the program uses, doesn't close them.
   Recieves: infile, infile file at direct address; outfile, outfile file at direct address.
   Returns: no return value
*/

void closeFiles(ifstream& infile, ofstream& outfile);
/* Purpose: closes input/output files. it closes files. the snoot drooped.
   Recieves: infile, infile file at direct address; outfile, outfile file at direct address.
   Returns: no return value
*/

int main()
{
    ifstream infile;
    ofstream outfile;
    openFiles(infile, outfile); // open files

    // outfile your name
    outfile << "REED HARTMAN" << endl;
    outfile << "CMPS 2433 - Program 4" << endl;
    outfile << "Acquaintance Graphs" << endl;
    outfile << "========================================" << endl;

    int numSets; // number of sets
    infile >> numSets; // reads the first line, which contains how many test cases are in the file.

    for (int set = 1; set <= numSets; set++)
    {
        int N;
        infile >> N;

        // Dynamically allocate names array
        // side-note: pointers are weird I learned them in OOP and had to refresh them for this
        string* names = new string[N];

        // Read friend names
        for (int i = 0; i < N; i++)
        {
            infile >> names[i];
        }

        // Dynamically allocate 2D adjacency matrix
        int** graph = new int*[N];

        for (int i = 0; i < N; i++){
            graph[i] = new int[N];
        }

        // Read acquaintance graph
        for (int i = 0; i < N; i++){
            for (int j = 0; j < N; j++){
                infile >> graph[i][j];
            }
        }

        // Print dataset heading
        outfile << endl;
        outfile << "DATA SET " << set << endl;
        outfile << "========================================" << endl;

        // Display acquaintance graph
        outfile << endl;
        outfile << "Acquaintance Graph:" << endl;

        printGraph(outfile, names, graph, N);

        // Find pairs that need introductions
        outfile << endl;
        outfile << "Introductions Needed:" << endl;

        findIntroductions(outfile, names, graph, N);

        outfile << "========================================" << endl; // page separation

        // Free dynamically allocated matrix memory
        for (int i = 0; i < N; i++)
        {
            delete[] graph[i];
        }

        delete[] graph;

        // Free dynamically allocated names memory
        delete[] names;
    }

    closeFiles(infile, outfile);

    cout << "Results saved to the output file" << endl;

    return 0;
}


// Prints the acquaintance graph
void printGraph(ofstream& outfile, string* names, int** graph, int N)
{
    // Print column headings
    outfile << setw(12) << " ";

    for (int i = 0; i < N; i++)
    {
        outfile << setw(10) << names[i];
    }

    outfile << endl;

    // Print matrix rows
    for (int i = 0; i < N; i++)
    {
        outfile << setw(12) << names[i];

        for (int j = 0; j < N; j++)
        {
            outfile << setw(10) << graph[i][j];
        }

        outfile << endl;
    }
}


// Finds all pairs of friends who do not know each other
void findIntroductions(ofstream& outfile, string* names, int** graph, int N)
{
    bool found = false;

    // Only examine the upper triangle of the matrix.
    // This prevents introducing A to B and then B to A.
    for (int i = 0; i < N; i++)
    {
        for (int j = i + 1; j < N; j++)
        {
            // A zero means these two friends do not know each other
            if (graph[i][j] == 0)
            {
                outfile << names[i] << " should meet "
                       << names[j] << endl;

                found = true;
            }
        }
    }

    if (!found)
    {
        outfile << "No introductions needed." << endl;
    }
}

// opens main input files
void openFiles (ifstream& infile, ofstream& outfile) // provided by instructor
{
    char inFileName[40];
    char outFileName[40];
    
    cout << "Enter the input file name: ";
    cin >> inFileName;
    infile.open(inFileName); // open infile file

    cout << "Enter the output file name: ";
    cin >> outFileName;
    outfile.open(outFileName); // open outfile file

    outfile << "infile file: " << inFileName << endl;
    outfile << "outfile file: " << outFileName << endl;
    outfile << endl;
}

// closes main program files
void closeFiles (ifstream& infile, ofstream& outfile)
{
    infile.close();
    outfile.close();
    cout << "files closed\n";
    outfile << "files closed\n";
}