#include<bits/stdc++.h>
using namespace std;

using u8 = uint8_t;
using u32 = uint32_t;
using u64 = uint64_t;

//Padding Function 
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
// Split the Block into the words
void create_W0_W15(const vector<u8>& block,u32 W[16]){
    for(int i=0;i<16;i++){
        int idx= i*4;
        W[i] = (((u32)block[idx] << 24)    |
               ((u32)block[idx+1] << 16)  |
               ((u32)block[idx+2] << 8)   |
               ((u32)block[idx+3]));
               //It acculmualet 4 , 8 bits words to create one 32 bit word 
    }
}

u32 rotr(u32 x, int n){
    return (x >> n | x << (32-n));  // Cyclic Rorate Right Function 
}

// Expands 16 words to 64 words 
void expand_w(u32 W[64]){
    for(int i=16 ;i<64 ;i++){
        u32 s0 = rotr(W[i-15],7) ^ rotr(W[i-15],18) ^ (W[i-15 ] >> 3);
        u32 s1 = rotr(W[i-2],17) ^ rotr(W[i-2],19) ^ (W[i-2] >> 10);
        W[i]= s0 + W[i-7] +s1 + W[i-16];
    }
}

int main(){

    string s = "abc"; // Original Message 

    vector<u8> msg(s.begin(),s.end());
    //Step 1: Padding 
    vector<u8> padded = sha256_pad(msg);

    //Loop through the block of 64 bytes 
    for(size_t offset = 0 ; offset< padded.size() ;offset+=64){
        //Extraccting the 64 Bytes 
        vector<u8> block(padded.begin() + offset,padded.begin() + offset + 64 );

        //Create W[0..15]
        u32 W[64];
        create_W0_W15(block,W);
        //Expands its with W[16..63]
        expand_w(W);

        //print the woerd for the verfication 
        cout << "---- Block starting at offset " << offset << " ----\n";
        for (int i = 0; i < 64; i++) {
            printf("W[%d] = %08x\n", i, W[i]);
        }

    }

    return 0;

}
