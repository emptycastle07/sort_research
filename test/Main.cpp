#include<iostream>
#include<vector>
#include<algorithm>
#include<random>
#include<cstdio>
#include<ctime>

using namespace std;

struct Result{
    double durationMs=0;
    long long compareCnt=0;
    long long swapCnt=0;
};

struct ExampleObj{
    int value=0;
    bool operator> (const ExampleObj& Other) const {
        return this->value > Other.value;
    }

    bool operator< (const ExampleObj& Other) const{
        return this->value < Other.value;
    }

    ExampleObj& operator= (int x){
        value = x;
        return *this;
    } 
};

int N = 1e9;
int minLen = 1024;
int maxLen = 1024*64;
int seed = 1e5;

template <typename T>
void quickSortHelper(vector<T>& src,int left,int right,Result& res);

template <typename T>
bool countedCompare(const vector<T>& src,int a,int b,long long& cmpCnt){
    cmpCnt++;
    return src[a] > src[b];
}

template <typename T>
void countedSwap(vector<T>& src,int a,int b,long long& swpCnt){
    swpCnt++;
    swap(src[a],src[b]);
}

template <typename T>
Result bubbleSort(vector<T>& src){
    clock_t start = clock();
    Result res;
    int len = src.size();
    for (int i=1;i<len;i++){
        for (int j=0;j<len-i;j++){
            if (countedCompare(src,j,j+1,res.compareCnt)){
                countedSwap(src,j,j+1,res.swapCnt);
            }
        }
    }
    clock_t end = clock();
    res.durationMs = (end-start)*1000.000/CLOCKS_PER_SEC;
    return res;
}

template <typename T>
Result selectSort(vector<T>& src){
    clock_t start = clock();
    Result res;
    int len = src.size();
    for (int i=0;i<len-1;i++){
        int minIndex = i;
        for (int j=i+1;j<len;j++){
            if (countedCompare(src,minIndex,j,res.compareCnt)){
                minIndex = j;
            }
        }
        if (minIndex!=i) countedSwap(src,minIndex,i,res.swapCnt);
    }
    clock_t end = clock();
    res.durationMs = (end-start)*1000.000/CLOCKS_PER_SEC;
    return res;
}

template <typename T>
Result quickSort(vector<T>& src){
    clock_t start = clock();
    Result res;
    int len = src.size();
    quickSortHelper(src,0,len-1,res);
    clock_t end = clock();
    res.durationMs = (end-start)*1000.000/CLOCKS_PER_SEC;
    return res;
}

template <typename T>
void quickSortHelper(vector<T>& src,int left,int right,Result& res){
    if (left>=right) return;
    int pivot = right;
    int lp = left,rp = right - 1;
    while(lp<=rp){
        while (lp<=rp && !countedCompare(src,lp,pivot,res.compareCnt)) lp++;
        while (lp<=rp && countedCompare(src,rp,pivot,res.compareCnt)) rp--;
        if (lp<rp){
            countedSwap(src,lp,rp,res.swapCnt);
            lp++;
            rp--;
        }
    }
    countedSwap(src,pivot,lp,res.swapCnt);
    quickSortHelper(src,left,lp-1,res);
    quickSortHelper(src,lp+1,right,res);
}

template <typename T>
void generate(vector<T>& src,vector<T>& origin,int maxL,const string& s){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1,N);
    src.resize(maxL);
    origin.resize(maxL);

    for (T &p:src){
        p = dis(gen);
    }

    if (s=="average"){       
    } else if (s=="positive"){
        sort(src.begin(),src.end());
    } else if (s=="reverse"){
        sort(src.begin(),src.end());
        for (int i=0 ; i<maxL ; i++){
            origin[i] = src[maxL-i-1];
        }
        src = origin;
    } else if (s=="normal"){
        normal_distribution<> normalDis(dis(gen),seed);
        for (T &p:src){
            p = normalDis(gen);
        }
    } else if (s=="object"){
    }
    origin = src;
}

template <typename T>
void contrast(const string& s){
    vector<T> src;
    vector<T> origin;
    for (int len = minLen; len <= maxLen ; len*=2 ){
        Result newZero,temp;
        generate<T>(src,origin,len,s);

        temp=newZero;
        src = origin;
        temp = bubbleSort(src);
        cout << s << ",BubbleSort," << len << "," << temp.swapCnt << "," << temp.compareCnt << "," << temp.durationMs << endl;

        temp=newZero;
        src = origin;
        temp = selectSort(src);
        cout << s << ",SelectSort," << len << "," << temp.swapCnt << "," << temp.compareCnt << "," << temp.durationMs << endl;

        temp=newZero;
        src = origin;
        temp = quickSort(src);
        cout << s << ",quickSort," << len << "," << temp.swapCnt << "," << temp.compareCnt << "," << temp.durationMs << endl;
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<string> v{"average","normal","positive","reverse","object"};
    cout << "Distribution,Algorithm,Size,SwapCount,CompareCount,DurationMs" << endl;
    for (const string& p:v){
        if (p=="object") contrast<ExampleObj>(p);
        else contrast<int>(p);
    }
    return 0;
}