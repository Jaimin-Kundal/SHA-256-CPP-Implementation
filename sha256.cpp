#include<bits/stdc++.h>
using namespace std;

using u8 = uint8_t;
using u64 = uint64_t;

vector<u8> sha256_pad(const vector<u8>& message){

    vector<u8> msg = message;

    // Original  Message Length  in 64 bits representation 
    u64 bit_len = (u64)msg.size() * 8ULL;

    //Add the '1' at the end of the original 
    msg.push_back(0x80); // '0x80 ' is 1000 0000 in bianry 

    //Adding Zeroes till we get the the length module 512 = 448
    while((msg.size() * 8ULL )% 512ULL != 448ULL){
        msg.push_back(0x00); // ' 0x00 ' is 0000 0000 in binary 
    } 

    // Add the size of msg in 64 bit binary prepresentation at the extreme end block 
     for(int i=7 ; i>=0 ;i--){
        msg.push_back((u8)(bit_len  >> (8 * i) & 0xFF )); 
        /* Here we take only 8 bits at the time from the starting  so we use right shift to do so 
        and then we mask it with 0xFF so we only get the necceasry 8 bits and then we do 
        type casting to u8 as the msked value is still u64 so we can store it in vector of u8
        
        */
    }

    return msg;

}

int main(){

    string s = "abc"; // Original Message 

    vector<u8> msg(s.begin(),s.end());
    
    vector<u8> padded = sha256_pad(msg);

    for (u8 b : padded) printf("%02x", b);
    printf("\n");

    return 0;

}
