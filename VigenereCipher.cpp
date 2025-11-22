#include "VigenereCipher.h"

/*
 * definition of the constructor
 */
VigenereCipher::VigenereCipher(string k):Cipher("Vigenere"){key = k;}

/*
 * definition of encode()
 */
bool VigenereCipher::encode(string msg) {
  encoded = msg; //resizes resulting string
  string resized_key(msg.size(),' ');//creates a string to store the key duplicated to the size of the message
  int j = 0;
  for(int i = 0; i < msg.size(); i++){ //duplicates key for every character in the message except spaces
    if(encoded.at(i) == ' '){ 
      resized_key.at(i) = ' ';
    } else {
      resized_key.at(i) = key.at(j);
      j++;
      if(j >= key.size()){
      j = 0;
      }
    }
  }
  for(int i = 0; i < msg.size(); i++){  //iterates through entered string
    if(isValidCharacter(msg.at(i))){
      if(msg.at(i)==' '){//skips spaces
        encoded.at(i) = ' ';
      }else{
        encoded.at(i) = (((resized_key.at(i)-'A') + (msg.at(i)-'A'))%26)+'A'; //algorithm for decoding Vigenere Cipher
      }
    }
    else return 0;
  }
  return 1;
  
} 

/*
 * definition of decode()
 */
bool VigenereCipher::decode(string msg) {
  decoded = msg; //resizes resulting string
  string resized_key(msg.size(),' '); //creates a string to store the key duplicated to the size of the message
  int j = 0;
  for(int i = 0; i < msg.size(); i++){//duplicates key except spaces up to size of encoded message
    if(decoded.at(i) == ' '){
      resized_key.at(i) = ' ';
    } else {
      resized_key.at(i) = key.at(j);
      j++;
      if(j >= key.size()){
        j = 0;
      }
    }
  }
  for(int i = 0; i < msg.size(); i++){//iterates through encoded string
    if(isValidCharacter(msg.at(i))){
      if(msg.at(i)==' '){//skips spaces
        decoded.at(i) = ' ';
      }else{
        decoded.at(i) = (((msg.at(i)-'A')-(resized_key.at(i)-'A')+26)%26)+'A';//algorithm for decoding Vigenere Cipher
      }
    }
    else return 0;
  }
  return 1;
}
