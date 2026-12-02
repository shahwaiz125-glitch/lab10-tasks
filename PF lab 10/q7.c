#include<stdio.h>

int finalBalance(int trans[],int n, int balance){
    if(n == 0){
        return balance;
    }else{
        balance = trans[n-1]+balance;
        finalBalance(trans,n-1,balance);
        
    }
     
}

int totalDeposits(int trans[],int n){
    if(n == 0){
        return 0;
    }else{
        if(trans[n-1] > 0){
            
            return trans[n-1]+totalDeposits(trans,n-1);
            
        }else{
            return totalDeposits(trans,n-1);
        }
    }
    
}

int copyLarge(int trans[] , int i , int n , int large[],int k){
    if(i == n){
        return k;
    }else{
        
        if(trans[i] <= -10000){
            large[k] = trans[i];
            copyLarge(trans,i+1,n,large,k+1);
        }else{
            return copyLarge(trans,i+1,n,large,k);
        }
    }
}

int main(){
    int trans[7]= {+20000, -5000, -12000, +8000, -25000, -2500, +15000};
    int large[7];
    int balance = 20000;
    int n = 7;
    int final_balance = finalBalance(trans,n,balance);
    printf("final balance: %d\n", final_balance);

    int deposits = totalDeposits(trans,n);
    printf("depositted amount: %d\n",deposits);

    int large_with = copyLarge(trans,0,n,large,0);
    printf("large amount (%d): ",large_with);
    for(int j =0; j< large_with; j++){
        printf("%d ", large[j]);
    }
}