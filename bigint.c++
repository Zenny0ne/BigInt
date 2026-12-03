#include<iostream>
#include<vector>

using namespace std;

class BigInt{
    public:
        BigInt(int n);
        BigInt(string n);

        BigInt operator=(int n);
        BigInt operator=(string n);
        BigInt operator=(BigInt n);

        bool operator==(int n);
        bool operator==(string n);
        bool operator==(BigInt n);

        bool operator!=(int n);
        bool operator!=(string n);
        bool operator!=(BigInt n);

        bool operator>(int n);
        bool operator>(string n);
        bool operator>(BigInt n);

        bool operator>=(int n);
        bool operator>=(string n);
        bool operator>=(BigInt n);

        bool operator<(int n);
        bool operator<(string n);
        bool operator<(BigInt n);

        bool operator<=(int n);
        bool operator<=(string n);
        bool operator<=(BigInt n);
        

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

BigInt::BigInt(int n){
    this->set_int_n(n);
}

BigInt::BigInt(string n){
    this->set_string_n(n);
}

BigInt BigInt::operator=(int n){
    this->n.clear();
    this->set_int_n(n);
}

BigInt BigInt::operator=(string n){
    this->n.clear();
    this->set_string_n(n);
}

BigInt BigInt::operator=(BigInt n){
    if(this != &n){
        this->n = n.n;
        this->negative = n.negative;
    }
    return *this;
}

bool BigInt::operator==(BigInt n){
    if(this->negative != n.negative){
        cout<<"SEGNI OPPOSTI"<<endl;
        return false;
    }else{
        if(this->n.size()!=n.n.size()){
            cout<<"LUNGHEZZA DIVERSA"<<endl;
            return false;
        }else{
            for(int i = 0;i<n.n.size();i++){
                if(this->n.at(i) != n.n.at(i)){
                    cout<<"NUMERI DIVERSI"<<endl;
                    return false;
                }
            }
        }
    }
    return true;
}

bool BigInt::operator==(int n){
    return *this == BigInt(n);
}

bool BigInt::operator==(string n){
    return *this == BigInt(n);
}

bool BigInt::operator!=(BigInt n){
    return !(*this == n);
}

bool BigInt::operator!=(int n){
    return *this != BigInt(n);
}

bool BigInt::operator!=(string n){
    return *this != BigInt(n);
}

bool BigInt::operator>(BigInt n){
    if(!this->negative && n.negative){
        return true;
    }else if(this->negative && !n.negative){
        return false;
    }else{
        
    }
}

int main(){
    return 0;
}