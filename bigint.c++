#include<iostream>
#include<vector>

using namespace std;

class BigInt{
    public:
        BigInt(int n);
        BigInt(string n);
    private:
        vector<int> n;
        bool negative;
        void set_int_n(int x);
        void set_string_n(string x);
};

void BigInt::set_int_n(int x){
    this->negative = x < 0;
    while(x > 0){
        int y = x % 10;
        x /= 10;
        this->n.push_back(y);
    }
}

void BigInt::set_string_n(string x){
    this->negative = x[0] == '-';
    for(int i = x.size()-1;i>=0;i--){
        this->n.push_back(x[i] - '0');
    }
    if(this->n[n.size()-1] > 9 || this->n[n.size()-1] < 0){
        this->n.pop_back();
    }
}

int main(){
    return 0;
}