#include <bits/stdc++.h>
using namespace std;

string s = "banana";
int n = s.length();

vector<int> suffixesIDs(n);
vector<string> suffixes(n);
vector<int> tags(n);
vector<int> r1(n);
vector<int> r2(n);

void initializeSuffixes(string s) {
    for (int i = 0; i < n; i++) {
        suffixes[i] = s.substr(i);
    }
}

void initializeTags(string s) {
    for (int i = 0; i < n; i++) {
        tags[i] = s[i] - 'a' + 1;
    }
}

void initializeIDs() {
    for (int i = 0; i < n; i++) {
        suffixesIDs[i] = i;
    }
}

void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (tags[L[i]] <= tags[R[j]])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortByTag(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int mid = (left + right) / 2;

    mergeSortByTag(arr, left, mid);
    mergeSortByTag(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

void assignInitialRanks() {
    int rank = 1;

    r1[suffixesIDs[0]] = rank;

    for (int i = 1; i < n; i++) {
        if (tags[suffixesIDs[i]] != tags[suffixesIDs[i - 1]])
            rank++;

        r1[suffixesIDs[i]] = rank;
    }
}

// Updated to accept step length k
int getSecondRank(int id, int k) {
    if (id + k < n)
        return r1[id + k];

    return 0;
}

void mergeBySecondRank(vector<int>& arr, int l, int m, int r, int step) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (getSecondRank(L[i], step) <= getSecondRank(R[j], step))
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortBySecondRank(vector<int>& arr, int left, int right, int step) {
    if (left >= right) return;

    int mid = (left + right) / 2;

    mergeSortBySecondRank(arr, left, mid, step);
    mergeSortBySecondRank(arr, mid + 1, right, step);

    mergeBySecondRank(arr, left, mid, right, step);
}

void mergeByFirstRank(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (r1[L[i]] <= r1[R[j]])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortByFirstRank(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int mid = (left + right) / 2;

    mergeSortByFirstRank(arr, left, mid);
    mergeSortByFirstRank(arr, mid + 1, right);

    mergeByFirstRank(arr, left, mid, right);
}

// Updated to accept step length k and return the highest rank assigned
int assignNewRanks(int k) {
    int rank = 1;

    r2[suffixesIDs[0]] = rank;

    for (int i = 1; i < n; i++) {
        int prev = suffixesIDs[i - 1];
        int curr = suffixesIDs[i];

        if (r1[prev] != r1[curr] ||
            getSecondRank(prev, k) != getSecondRank(curr, k)) {
            rank++;
        }

        r2[curr] = rank;
    }

    return rank;
}

int main() {
    // 1. Initial setup (prefixes of length 1)
    initializeSuffixes(s);
    initializeTags(s);
    initializeIDs();

    mergeSortByTag(suffixesIDs, 0, n - 1);
    assignInitialRanks();

    // 2. Prefix doubling loop (k = 1, 2, 4, ...)
    for (int k = 1; k < n; k *= 2) {
        // Stable sort by second half (id + k), then by first half (id)
        mergeSortBySecondRank(suffixesIDs, 0, n - 1, k);
        mergeSortByFirstRank(suffixesIDs, 0, n - 1);

        // Compute new equivalence classes in r2 and get max rank
        int maxRank = assignNewRanks(k);

        // Update r1 with the newly computed ranks for the next iteration
        r1 = r2;

        // Termination condition: all n suffixes have distinct ranks (1..n)
        if (maxRank == n) {
            break;
        }
    }

    // 3. Output the final Suffix Array
    cout << "Suffix Array for \"" << s << "\":\n";
    for (int i = 0; i < n; i++) {
        int id = suffixesIDs[i];
        cout << id << " : " << suffixes[id] << "\n";
    }

    return 0;
}
