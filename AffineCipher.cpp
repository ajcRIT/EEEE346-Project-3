#include "AffineCipher.h"

/*
 * definition of the constructor
 */
AffineCipher::AffineCipher (int a, int b):Cipher("Affine") {slope = a; intercept = b;}
/*
 * definition of encode()
 */
bool AffineCipher::encode(string msg) {
  encoded = msg; //resizes resulting string
  for(int i = 0; i < msg.size(); i++){//iterates through string
    if(isValidCharacter(msg.at(i))){
      if(msg.at(i) == ' '){//skips spaces
        encoded.at(i) = ' ';
      } else{
        int ascii = msg.at(i) - 'A';
        encoded.at(i) = ((slope*ascii + intercept)%26)+'A';//algorithm for encoding Affine Cipher
      }
    }
    else {return 0;}
  }
    return 1;
}

/*
 * definition of decode()
 */
bool AffineCipher::decode(string msg) {
  int a_inv;
  decoded = msg;//resizes resulting string
  for (int i = 1; i < 26; i++) {
    if (((slope * i) % 26) == 1) {//creates value of a^-1 (modular multiplicative inverse)
      a_inv = i;
    }
  }
  for(int i = 0; i < msg.size(); i++)//iterates through encoded string
    if(isValidCharacter(msg.at(i))){
      if(msg.at(i) == ' '){
        decoded.at(i) = ' ';//skips spaces
      } else{
        int ascii = msg.at(i) - 'A';
        decoded.at(i) = (a_inv*((ascii - intercept + 26)%26))%26 + 'A';//algorithm for decoding Affine Cipher
      }
    }
    else return 0;
  return 1;
}
