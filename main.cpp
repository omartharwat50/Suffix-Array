#include <bits/stdc++.h>
using namespace std;
string s="banana";
int n=s.length();
vector<int> suffixesIDs(n);
vector<int>suffixes(n);
vector<int> tags(n);
vector<int> r1(n);
vector<int> r2(n);

void initializeSuffixes(string s) {
    int n=s.length();
    for (int i = 0; i < n; i++) {
        suffixes[i] = s.substr(i, s.length() - i);
    }
}
void initializeTags(string s) {
    for (int i = 0; i < n; i++) {
        tags[i] = s[i] - 'a' + 1;
    }

}
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; i++) {
        L[i] =  arr[l + i];
    }

    for (int j = 0; j < n2; j++) {
        R[j] = arr[m + 1 + j];
    }
    int i = 0, j = 0;
    int k = l;

    while (i < n1 && j < n2) {
        if (tags[L[i]] <= tags[R[j]]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    delete[] L;
    delete[] R;
}
void mergeSortByTag(int arr[], int left, int right) {

    if (left >= right) {
        return;
    }
    int mid = (left+right)/2;
    mergeSortByTag(arr, left, mid);
    mergeSortByTag(arr, mid+1, right);
    merge(arr, left, mid, right);

}
void assignInitialRanks();

void mergeSortBySecondRank();
void mergeSortByFirstRank();
bool compareRanks(int a, int b);
void assignNewRanks();


int main() {


}