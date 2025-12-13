#include<bits/stdc++.h>
using namespace std;

using u8 = uint8_t;
using u32 = uint32_t;
using u64 = uint64_t;

// HEX values of Fractional part of cube root of First 64 Prime Numbers 
const u32 K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// HEX Values of Fractional Part of Square root of first 8 Prime Numbers
u32 H[8] = {
    0x6a09e667,
    0xbb67ae85,
    0x3c6ef372,
    0xa54ff53a,
    0x510e527f,
    0x9b05688c,
    0x1f83d9ab,
    0x5be0cd19
};

// Rotate Function
u32 rotr(u32 x, int n){
    return (x >> n | x << (32 - n));  // Cyclic Rotate Right Function 
}

// Capital Sigma0 Function
u32 Sigma0(u32 x){
    return rotr(x,2) ^ rotr(x,13) ^ rotr(x,22);
}

// Capital Sigma1 Function 
u32 Sigma1(u32 x){
    return rotr(x,6) ^ rotr(x,11) ^ rotr(x,25);
}

// Choice Function
u32 Ch(u32 x, u32 y ,u32 z){
    return (x & y) ^ (~x & z);
}

// Major Function 
u32 Maj(u32 x, u32 y, u32 z){
    return (x & y) ^ (x & z) ^ (y & z);
}

// Compression function 
void sha256_compress(u32 W[64], u32 H[8]){
    u32 a = H[0];
    u32 b = H[1];
    u32 c = H[2];
    u32 d = H[3];
    u32 e = H[4];
    u32 f = H[5];
    u32 g = H[6];
    u32 h = H[7];
    
    for(int i=0 ; i< 64 ;i++){
        u32 T1 = h + Sigma1(e) + Ch(e,f,g) + K[i] + W[i];
        u32 T2 = Sigma0(a) + Maj(a,b,c);

        h = g;
        g = f;
        f = e;
        e = d + T1;
        d = c;
        c = b;
        b = a;
        a = T1 + T2;
    }

    H[0] += a;
    H[1] += b;
    H[2] += c;
    H[3] += d;
    H[4] += e;
    H[5] += f;
    H[6] += g;
    H[7] += h;
}

// Padding Function 
vector<u8> sha256_pad(const vector<u8>& message){

    vector<u8> msg = message;

    // Original Message Length in 64 bits representation 
    u64 bit_len = (u64)msg.size() * 8ULL;

    // Add the '1' at the end of the original 
    msg.push_back(0x80); // '0x80' is 1000 0000 in binary 

    // Adding Zeroes till we get the length modulo 512 = 448
    while((msg.size() * 8ULL ) % 512ULL != 448ULL){
        msg.push_back(0x00); // '0x00' is 0000 0000 in binary 
    } 

    // Add the size of msg in 64 bit binary representation at the extreme end block 
    for(int i = 7 ; i >= 0 ; i--){
        msg.push_back((u8)(bit_len >> (8 * i) & 0xFF)); 
        /* Here we take only 8 bits at a time from the starting, so we use right shift
           and then mask it with 0xFF so we only get the necessary 8 bits and then
           we do type casting to u8 as the masked value is still u64 so we can store
           it in vector of u8
        */
    }

    return msg;
}

// Split the Block into the words
void create_W0_W15(const vector<u8>& block,u32 W[16]){
    for(int i = 0; i < 16; i++){
        int idx = i * 4;
        W[i] = (((u32)block[idx] << 24)    |
                ((u32)block[idx + 1] << 16) |
                ((u32)block[idx + 2] << 8)  |
                ((u32)block[idx + 3]));
        // It accumulates 4, 8-bit words to create one 32-bit word 
    }
}

// Expands 16 words to 64 words 
void expand_w(u32 W[64]){
    for(int i = 16 ; i < 64 ; i++){
        u32 s0 = rotr(W[i-15],7) ^ rotr(W[i-15],18) ^ (W[i-15] >> 3);
        u32 s1 = rotr(W[i-2],17) ^ rotr(W[i-2],19) ^ (W[i-2] >> 10);
        W[i] = s0 + W[i-7] + s1 + W[i-16];
    }
}

int main(){

    string s = "abc"; // Original Message 

    vector<u8> msg(s.begin(), s.end());

    // Step 1: Padding 
    vector<u8> padded = sha256_pad(msg);

    // Loop through the block of 64 bytes 
    for(size_t offset = 0 ; offset < padded.size() ; offset += 64){
        // Extracting the 64 Bytes 
        vector<u8> block(padded.begin() + offset, padded.begin() + offset + 64);

        // Create W[0..15]
        u32 W[64];
        create_W0_W15(block, W);

        // Expands it with W[16..63]
        expand_w(W);

        // Compress The Block 
        sha256_compress(W, H);
    }

    // Hashed Value 
    for(int i = 0; i < 8; i++){
        printf("%08x", H[i]);
    }
    cout << endl;

    return 0;
}
