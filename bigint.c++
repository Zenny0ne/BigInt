#include<iostream>
#include<vector>
#include <cstring>

using namespace std;

class BigInt{
    public:
        BigInt();
        BigInt(int n);
        BigInt(const char* n);

        BigInt operator=(int n);
        BigInt operator=(const char* n);
        BigInt operator=(BigInt n);

        bool operator==(int n);
        bool operator==(const char* n);
        bool operator==(BigInt n);

        bool operator!=(int n);
        bool operator!=(const char* n);
        bool operator!=(BigInt n);

        bool operator>(int n);
        bool operator>(const char* n);
        bool operator>(BigInt n);

        bool operator>=(int n);
        bool operator>=(const char* n);
        bool operator>=(BigInt n);

        bool operator<(int n);
        bool operator<(const char* n);
        bool operator<(BigInt n);

        bool operator<=(int n);
        bool operator<=(const char* n);
        bool operator<=(BigInt n);

        BigInt operator+(int n);
        BigInt operator+(const char* n);
        BigInt operator+(BigInt n);

        BigInt operator+=(int n);
        BigInt operator+=(const char* n);
        BigInt operator+=(BigInt n);

        BigInt operator-(int n);
        BigInt operator-(const char* n);
        BigInt operator-(BigInt n);

        BigInt operator-=(int n);
        BigInt operator-=(const char* n);
        BigInt operator-=(BigInt n);

        BigInt operator*(int n);
        BigInt operator*(const char* n);
        BigInt operator*(BigInt n);
        
        BigInt operator*=(int n);
        BigInt operator*=(const char* n);
        BigInt operator*=(BigInt n);
        
        BigInt operator/(int n);
        BigInt operator/(const char* n);
        BigInt operator/(BigInt n);
        
        BigInt operator/=(int n);
        BigInt operator/=(const char* n);
        BigInt operator/=(BigInt n);   

        BigInt abs();

        friend ostream& operator<<(ostream& os, BigInt n);

    private:
        vector<int> n;
        bool negative;
        void set_int_n(int x);
        void set_string_n(const char* x);
};

void BigInt::set_int_n(int x){
    this->negative = x < 0;
    long long value = x;
    if(value < 0){
        value = -value;
    }
    do{
        this->n.push_back(value % 10);
        value /= 10;
    }while(value > 0);
}

void BigInt::set_string_n(const char* x) {
    this->negative = x[0] == '-';
    size_t start = this->negative ? 1 : 0;

    for (size_t i = strlen(x); i > start; --i) {
        this->n.push_back(x[i - 1] - '0');
    }
}

BigInt::BigInt(){
    this->negative = false;
}

BigInt::BigInt(int n){
    this->set_int_n(n);
}

BigInt::BigInt(const char* n){
    this->set_string_n(n);
}

BigInt BigInt::abs(){
    BigInt n(*this);
    n.negative = false;
    return n;
}

ostream& operator<<(ostream& os, BigInt n){
    if(n.negative){
        os<<"-";
    }
    for(int i = n.n.size()-1;i>=0;i--){
        os<<n.n.at(i);
    }
    return os;
}

BigInt BigInt::operator=(int n){
    this->n.clear();
    this->set_int_n(n);
    return *this;
}

BigInt BigInt::operator=(const char* n){
    this->n.clear();
    this->set_string_n(n);
    return *this;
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

bool BigInt::operator==(const char* n){
    return *this == BigInt(n);
}

bool BigInt::operator!=(BigInt n){
    return !(*this == n);
}

bool BigInt::operator!=(int n){
    return *this != BigInt(n);
}

bool BigInt::operator!=(const char* n){
    return *this != BigInt(n);
}

bool BigInt::operator>(BigInt n){
    if(!this->negative && n.negative){
        return true;
    }else if(this->negative && !n.negative){
        return false;
    }else{
        if(this->n.size() > n.n.size()){
            if(!this->negative && !n.negative){
                return true;
            }else{
                return false;
            }
        }else if(this->n.size() < n.n.size()){
            if(!this->negative && !n.negative){
                return false;
            }else{
                return true;
            }  
        }else{
            for(int i = 0;i<this->n.size();i++){
                if(this->n.at(i) > n.n.at(i)){
                    if(!this->negative && !n.negative){
                        return true;
                    }else{
                        return false;
                    }
                }
                if(this->n.at(i) < n.n.at(i)){
                    if(!this->negative && !n.negative){
                        return false;
                    }else{
                        return true;
                    }
                }
            }
            return true;
        }
    }
}

bool BigInt::operator>(int n){
    return *this > BigInt(n);
}

bool BigInt::operator>(const char* n){
    return *this > BigInt(n);
}

bool BigInt::operator>=(BigInt n){
    return *this > n || *this == n;
}

bool BigInt::operator>=(int n){
    return *this >= BigInt(n);
}

bool BigInt::operator>=(const char* n){
    return *this >= BigInt(n);
}

bool BigInt::operator<(BigInt n){
    return n > *this;
}

bool BigInt::operator<(int n){
    return *this < BigInt(n);
}

bool BigInt::operator<(const char* n){
    return *this < BigInt(n);
}

bool BigInt::operator<=(BigInt n){
    return *this < n || *this == n;
}

bool BigInt::operator<=(int n){
    return *this <= BigInt(n);
}

bool BigInt::operator<=(const char* n){
    return *this <= BigInt(n);
}

BigInt BigInt::operator+(BigInt n){
    if(!this->negative && n.negative){
        return *this - n;
    }else if(this->negative && !n.negative){
        return n - *this;
    }else if(this->negative && n.negative){
        BigInt x = this->abs() + n.abs();
        x.negative = true;
        return x;
    }else{
        BigInt x;

        int max = this->n.size() > n.n.size() ? this->n.size() : n.n.size();
        int rip = 0;

        for (int i = 0; i < max; i++) {
            int a = i < this->n.size() ? this->n[i] : 0;
            int b = i < n.n.size() ? n.n[i] : 0;
            int res = a + b + rip;

            x.n.push_back(res % 10);
            rip = res / 10;
        }

        if (rip != 0) {
            x.n.push_back(rip);
        }
        return x;
    }
}

BigInt BigInt::operator+(int n){
    return *this + BigInt(n);
}

BigInt BigInt::operator+(const char* n){
    return *this + BigInt(n);
}

BigInt BigInt::operator+=(BigInt n){
    *this = *this + n;
    return *this;
}

BigInt BigInt::operator+=(int n){
    *this += BigInt(n);
    return *this;
}

BigInt BigInt::operator+=(const char* n){
    *this += BigInt(n);
    return *this;
}

BigInt BigInt::operator-(BigInt n){
    if(!this->negative && n.negative){
        return *this + n.abs();
    }else if(this->negative && !n.negative){
        BigInt x = this->abs() + n;
        x.negative = true;
        return x;
    }else if(this->negative && n.negative){
        return n.abs() - *this;
    }else{
        if(*this < n){
            BigInt x = n - *this;
            x.negative = true;
            return x;
        }else{
            BigInt x;
            int borrow = 0;

            for(size_t i = 0; i < this->n.size(); i++){
                int a = this->n[i];
                int b = i < n.n.size() ? n.n[i] : 0;
                int digit = a - b - borrow;

                if(digit < 0){
                    digit += 10;
                    borrow = 1;
                }else{
                    borrow = 0;
                }

                x.n.push_back(digit);
            }

            while(x.n.size() > 1 && x.n.back() == 0){
                x.n.pop_back();
            }
            if(x.n.empty()){
                x.n.push_back(0);
            }
            return x;
        }
    }
}

BigInt BigInt::operator-(int n){
    return *this - BigInt(n);
}

BigInt BigInt::operator-(const char* n){
    return *this - BigInt(n);
}

BigInt BigInt::operator-=(BigInt n){
    *this = *this - n;
    return *this;
}

BigInt BigInt::operator-=(int n){
    *this = *this - BigInt(n);
    return *this;
}

BigInt BigInt::operator-=(const char* n){
    *this = *this - BigInt(n);
    return *this;
}

BigInt BigInt::operator*(BigInt n){
    BigInt result;
    size_t lhs_size = this->n.size();
    size_t rhs_size = n.n.size();

    while(lhs_size > 0 && this->n[lhs_size - 1] == 0){
        lhs_size--;
    }
    while(rhs_size > 0 && n.n[rhs_size - 1] == 0){
        rhs_size--;
    }

    if(lhs_size == 0 || rhs_size == 0){
        result.n.push_back(0);
        return result;
    }

    result.n.assign(lhs_size + rhs_size, 0);
    for(size_t i = 0; i < lhs_size; i++){
        int carry = 0;
        for(size_t j = 0; j < rhs_size; j++){
            int product = result.n[i + j] + this->n[i] * n.n[j] + carry;
            result.n[i + j] = product % 10;
            carry = product / 10;
        }
        result.n[i + rhs_size] = carry;
    }

    while(result.n.size() > 1 && result.n.back() == 0){
        result.n.pop_back();
    }
    result.negative = this->negative != n.negative;
    return result;
}

BigInt BigInt::operator*(int n){
    return *this * BigInt(n);
}

BigInt BigInt::operator*(const char* n){
    return *this * BigInt(n);
}

BigInt BigInt::operator*=(BigInt n){
    *this = *this * n;
    return *this;
}

BigInt BigInt::operator*=(int n){
    *this = *this * BigInt(n);
    return *this;
}

BigInt BigInt::operator*=(const char* n){
    *this = *this * BigInt(n);
    return *this;
}

int main(){
    BigInt a = "77";
    BigInt b = "77";
    BigInt c = a * b;
    cout<<a<<endl<<b<<endl<<c<<endl;
    return 0;
}