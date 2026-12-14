#include <iostream>
#include <string>
#include <vector>
using namespace std;

string s;
int n;

vector<int> suffixesIDs;
vector<int> tags;
vector<int> r1;
vector<int> r2;

void initializeTags()
{
    for(int i=0; i<n; i++)
    {
        tags[i]=s[i];
    }
}

void initializeIDs()
{
    for(int i=0; i<n; i++)
    {
        suffixesIDs[i]=i;
    }
}

void merge(vector<int>& arr, int l, int m, int r)
{
    int n1=m-l+1;
    int n2=r-m;

    vector<int> L(n1);
    vector<int> R(n2);

    for(int i=0; i<n1; i++) L[i]=arr[l+i];
    for(int j=0; j<n2; j++) R[j]=arr[m+1+j];

    int i=0;
    int j=0;
    int k=l;

    while(i<n1 && j<n2)
    {
        if(tags[L[i]]<=tags[R[j]])
        {
            arr[k]=L[i];
            i++;
        }
        else
        {
            arr[k]=R[j];
            j++;
        }
        k++;
    }

    while(i<n1)
    {
        arr[k]=L[i];
        i++; k++;
    }

    while(j<n2)
    {
        arr[k]=R[j];
        j++; k++;
    }
}

void mergeSortByTag(vector<int>& arr, int left, int right)
{
    if(left>=right) return;

    int mid=(left+right)/2;

    mergeSortByTag(arr, left, mid);
    mergeSortByTag(arr, mid+1, right);

    merge(arr, left, mid, right);
}

int assignInitialRanks()
{
    int rank=1;

    r1[suffixesIDs[0]]=rank;

    for(int i=1; i<n; i++)
    {
        if(tags[suffixesIDs[i]]!=tags[suffixesIDs[i-1]]) rank++;
        r1[suffixesIDs[i]]=rank;
    }

    return rank;
}

int getSecondRank(int id, int k)
{
    if(id+k<n) return r1[id+k];
    return 0;
}

void mergeBySecondRank(vector<int>& arr, int l, int m, int r, int step)
{
    int n1=m-l+1;
    int n2=r-m;

    vector<int> L(n1);
    vector<int> R(n2);

    for(int i=0; i<n1; i++) L[i]=arr[l+i];
    for(int j=0; j<n2; j++) R[j]=arr[m+1+j];

    int i=0;
    int j=0;
    int k=l;

    while(i<n1 && j<n2)
    {
        if(getSecondRank(L[i], step)<=getSecondRank(R[j], step))
        {
            arr[k]=L[i];
            i++;
        }
        else
        {
            arr[k]=R[j];
            j++;
        }
        k++;
    }

    while(i<n1)
    {
        arr[k]=L[i];
        i++; k++;
    }

    while(j<n2)
    {
        arr[k]=R[j];
        j++; k++;
    }
}

void mergeSortBySecondRank(vector<int>& arr, int left, int right, int step)
{
    if(left>=right) return;

    int mid=(left+right)/2;

    mergeSortBySecondRank(arr, left, mid, step);
    mergeSortBySecondRank(arr, mid+1, right, step);

    mergeBySecondRank(arr, left, mid, right, step);
}

void mergeByFirstRank(vector<int>& arr, int l, int m, int r)
{
    int n1=m-l+1;
    int n2=r-m;

    vector<int> L(n1);
    vector<int> R(n2);

    for(int i=0; i<n1; i++) L[i]=arr[l+i];
    for(int j=0; j<n2; j++) R[j]=arr[m+1+j];

    int i=0;
    int j=0;
    int k=l;

    while(i<n1 && j<n2)
    {
        if(r1[L[i]]<=r1[R[j]])
        {
            arr[k]=L[i];
            i++;
        }
        else
        {
            arr[k]=R[j];
            j++;
        }
        k++;
    }

    while(i<n1)
    {
        arr[k]=L[i];
        i++; k++;
    }

    while(j<n2)
    {
        arr[k]=R[j];
        j++; k++;
    }
}

void mergeSortByFirstRank(vector<int>& arr, int left, int right)
{
    if(left>=right) return;

    int mid=(left+right)/2;

    mergeSortByFirstRank(arr, left, mid);
    mergeSortByFirstRank(arr, mid+1, right);

    mergeByFirstRank(arr, left, mid, right);
}

int assignNewRanks(int k)
{
    int rank=1;

    r2[suffixesIDs[0]]=rank;

    for(int i=1; i<n; i++)
    {
        int prev=suffixesIDs[i-1];
        int curr=suffixesIDs[i];

        if(r1[prev]!=r1[curr] || getSecondRank(prev, k)!=getSecondRank(curr, k))
        {
            rank++;
        }

        r2[curr]=rank;
    }

    return rank;
}

void printInverseSuffixArray(int iteration)
{
    cout<<"Inverse suffix array after iteration "<<iteration<<": ";
    for(int i=0; i<n; i++)
    {
        cout<<r1[i]<<" ";
    }
    cout<<endl;
}

void buildSuffixArray(const string& str)
{
    s=str;
    n=s.length();

    suffixesIDs.assign(n, 0);
    tags.assign(n, 0);
    r1.assign(n, 0);
    r2.assign(n, 0);

    if(n==0) return;

    initializeTags();
    initializeIDs();
    mergeSortByTag(suffixesIDs, 0, n-1);
    int maxRank=assignInitialRanks();
    int iteration=0;
    printInverseSuffixArray(iteration);

    int k=1;
    while(maxRank<n)
    {
        mergeSortBySecondRank(suffixesIDs, 0, n-1, k);
        mergeSortByFirstRank(suffixesIDs, 0, n-1);

        maxRank=assignNewRanks(k);
        r1=r2;

        k*=2;
        iteration++;
        printInverseSuffixArray(iteration);
    }
}

void printSuffixArray()
{
    cout<<"Suffix array: ";
    for(int i=0; i<n; i++)
    {
        cout<<suffixesIDs[i]<<" ";
    }
    cout<<endl;
}

int main()
{
    string str;
    cout<<"Enter the string: ";
    cin>>str;

    buildSuffixArray(str);
    printSuffixArray();

    return 0;
}