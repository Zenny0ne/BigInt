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
    while(x > 0){
        int y = x % 10;
        x /= 10;
        this->n.push_back(y);
    }
}

void BigInt::set_string_n(const char* x){
    this->negative = x[0] == '-';
    for(int i = strlen(x);i>=0;i--){
        this->n.push_back(x[i] - '0');
    }
    if(this->n[n.size()-1] > 9 || this->n[n.size()-1] < 0){
        this->n.pop_back();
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
    }else{
        for(int i = n.n.size()-1;i>=0;i--){
            os<<n.n.at(i);
        }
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
        vector<int> maxv = this->n.size() > n.n.size() ? this->n : n.n;

        int min = this->n.size() < n.n.size() ? this->n.size() : n.n.size();
        vector<int> minv = this->n.size() < n.n.size() ? this->n : n.n;

        int rip = 0;
        for(int i = 0;i<max;i++){
            int a = maxv.at(i);
            int b = i >= min ? 0 : minv.at(i);
            int res = a + b + rip;
            if(res > 9){
                rip = res / 10;
                res = res % 10;
            }
            x.n.push_back(res);
        }
        if(rip != 0){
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

            int max = this->n.size() > n.n.size() ? this->n.size() : n.n.size();
            vector<int> maxv = this->n.size() > n.n.size() ? this->n : n.n;

            int min = this->n.size() < n.n.size() ? this->n.size() : n.n.size();
            vector<int> minv = this->n.size() < n.n.size() ? this->n : n.n;

            for(int i=0;i<max;i++){
                int a = maxv.at(i);
                int b = i >= min ? 0 : minv.at(i);
                int res = 0;
                if(a-b < 0){
                    res = (a+10) - b;
                    int c = maxv.at(i+1);
                    int j = i+1;
                    if(c == 0){
                        while(maxv.at(j) == 0 && j < min){
                            maxv.at(j) = 9;
                            j++;
                        }
                    }else{
                        maxv.at(i+1) -= 1;
                    }
                }else{
                    res = a - b;
                }
                x.n.push_back(res);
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
    BigInt h;

    vector<int> a = this->n;
    vector<int> b = n.n;

    vector<BigInt> sums;
    int rip = 0;
    for(int i = 0; i < b.size(); i++){
        for(int j = 0; j < a.size(); j++){
            int x = b.at(i);
            int y = a.at(j);
            BigInt sum;
            int z = (x * y) + rip;
            int res = 0;
            if(z > 9){
                res = z % 10;
                rip = z / 10;
                h.n.push_back(res);
            }else{
                h.n.push_back(z);
            }
        }
        sums.push_back(h);
    }
    BigInt res = sums.at(0);
    if(sums.size()>1){
        int x = 10;
        for(int i = 1;i<sums.size();i++){
            res += (sums.at(i)*x);
            x *= 10;
        }
    }
    return res;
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
    BigInt a = "1";
    BigInt b = 2;
    BigInt c = a + b;
    cout<<a<<endl<<b<<endl<<c;
    return 0;
}