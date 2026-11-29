// Reed Hartman
// CMPS 2433
// Catherine Stringfellow
// Program 4 Assignment


#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

#define DEBUG true

// Function prototypes
void printGraph(ofstream& output, string* names, int** graph, int N);
void findIntroductions(ofstream& output, string* names, int** graph, int N);

int main()
{
    ifstream input("Friends.dat");
    ofstream output("FriendsOut.dat");

    if (!input)
    {
        cout << "Error opening Friends.dat!" << endl;
        return 1;
    }

    if (!output)
    {
        cout << "Error creating FriendsOut.dat!" << endl;
        return 1;
    }

    // Output your name
    output << "Name: YOUR NAME HERE" << endl;
    output << "CMPS 2433 - Program 4" << endl;
    output << "Acquaintance Graphs" << endl;
    output << "========================================" << endl;

    int numSets;

    input >> numSets;

    for (int set = 1; set <= numSets; set++)
    {
        int N;

        input >> N;

        // Dynamically allocate names array
        string* names = new string[N];

        // Read friend names
        for (int i = 0; i < N; i++)
        {
            input >> names[i];
        }

        // Dynamically allocate 2D adjacency matrix
        int** graph = new int*[N];

        for (int i = 0; i < N; i++){
            graph[i] = new int[N];
        }

        // Read acquaintance graph
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++){
                input >> graph[i][j];
            }
        }

        // Print dataset heading
        output << endl;
        output << "DATA SET " << set << endl;
        output << "========================================" << endl;

        // Display acquaintance graph
        output << endl;
        output << "Acquaintance Graph:" << endl;

        printGraph(output, names, graph, N);

        // Find pairs that need introductions
        output << endl;
        output << "Introductions Needed:" << endl;

        findIntroductions(output, names, graph, N);

        output << "========================================" << endl;

        // Free dynamically allocated matrix memory
        for (int i = 0; i < N; i++)
        {
            delete[] graph[i];
        }

        delete[] graph;

        // Free dynamically allocated names memory
        delete[] names;
    }

    input.close();
    output.close();

    cout << "Program completed successfully." << endl;
    cout << "Results saved to FriendsOut.dat." << endl;

    return 0;
}


// Prints the acquaintance graph
void printGraph(ofstream& output, string* names, int** graph, int N)
{
    // Print column headings
    output << setw(12) << " ";

    for (int i = 0; i < N; i++)
    {
        output << setw(10) << names[i];
    }

    output << endl;

    // Print matrix rows
    for (int i = 0; i < N; i++)
    {
        output << setw(12) << names[i];

        for (int j = 0; j < N; j++)
        {
            output << setw(10) << graph[i][j];
        }

        output << endl;
    }
}


// Finds all pairs of friends who do not know each other
void findIntroductions(ofstream& output, string* names, int** graph, int N)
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
                output << names[i] << " should meet "
                       << names[j] << endl;

                found = true;
            }
        }
    }

    if (!found)
    {
        output << "No introductions needed." << endl;
    }
}