#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Global constants
const int MAX_CANDIDATES = 3;

// Function prototypes
void DisplayCandidates(string candidates[], int totalCandidates);
void CastVote(int votes[], int choice, int totalCandidates);
void DisplayResults(string candidates[], int votes[], int totalCandidates);
int FindWinner(int votes[], int totalCandidates);
void SaveToFile(string candidates[], int votes[], int totalCandidates);

int main()
{
    string candidates[MAX_CANDIDATES] = {"Candidate A", "Candidate B", "Candidate C"};
    int votes[MAX_CANDIDATES] = {0, 0, 0};

    int totalVoters;
    cout << "Enter total number of voters: ";
    cin >> totalVoters;

    for (int i = 0; i < totalVoters; i++)
    {
        string voterName;
        int voterID;
        int choice;

        cout << "\nVoter " << i + 1 << endl;
        cout << "Enter voter name: ";
        cin >> voterName;
        cout << "Enter voter ID: ";
        cin >> voterID;

        DisplayCandidates(candidates, MAX_CANDIDATES);

        cout << "Enter your choice (1-" << MAX_CANDIDATES << "): ";
        cin >> choice;

        if (choice >= 1 && choice <= MAX_CANDIDATES)
        {
            CastVote(votes, choice - 1, MAX_CANDIDATES);
            cout << "Vote cast successfully!" << endl;
        }
        else
        {
            cout << "Invalid choice! Vote not counted." << endl;
        }
    }

    DisplayResults(candidates, votes, MAX_CANDIDATES);

    int winnerIndex = FindWinner(votes, MAX_CANDIDATES);
    cout << "\nWinner is: " << candidates[winnerIndex] << endl;

    SaveToFile(candidates, votes, MAX_CANDIDATES);

    return 0;
}

// Function to display candidates
void DisplayCandidates(string candidates[], int totalCandidates)
{
    cout << "\nList of Candidates:" << endl;
    for (int i = 0; i < totalCandidates; i++)
    {
        cout << i + 1 << ". " << candidates[i] << endl;
    }
}

// Function to cast vote
void CastVote(int votes[], int choice, int totalCandidates)
{
    votes[choice]++;
}

// Function to display results
void DisplayResults(string candidates[], int votes[], int totalCandidates)
{
    cout << "\nFinal Voting Results:" << endl;
    for (int i = 0; i < totalCandidates; i++)
    {
        cout << candidates[i] << " : " << votes[i] << " votes" << endl;
    }
}

// Function to find winner
int FindWinner(int votes[], int totalCandidates)
{
    int maxVotes = votes[0];
    int winnerIndex = 0;

    for (int i = 1; i < totalCandidates; i++)
    {
        if (votes[i] > maxVotes)
        {
            maxVotes = votes[i];
            winnerIndex = i;
        }
    }

    return winnerIndex;
}

// Function to save data to file
void SaveToFile(string candidates[], int votes[], int totalCandidates)
{
    ofstream file("VotingResults.txt");

    if (file.is_open())
    {
        file << "Voting Results:\n";
        for (int i = 0; i < totalCandidates; i++)
        {
            file << candidates[i] << " : " << votes[i] << " votes\n";
        }
        file.close();
        cout << "\nResults saved to file successfully." << endl;
    }
    else
    {
        cout << "Error opening file." << endl;
    }
}
