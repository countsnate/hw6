#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        // make the array for the 5 flot 
        unsigned long long Harr[5] = {0}; // all set to 0 
        
        // end of the string is last
        int last = k.size();  // trak 

        // start at slot 4 
        int slot = 4;
      while(last >0) {
        // star 6 letters - last 
        int first = last-6; 
        //  cant go below 0 here so 
          if (first<0) {
            first =0; 
          }
          // unasin to track numer to store in the arry spot 
          unsigned long long val= 0; 
          // loop through the letters 
          for (int i= first; i< last; i++) {
            // shift and add note base 36 
            val = val*36 +letterDigitToNumber(k[i]); // at each position in k strig 

          }

          // put it in the hash arry slot 
          Harr[slot] =val; 
          slot = slot-1;  // next one goes left 
          last = first; 


      }
      // mutliply the r values for each 
      unsigned long long final =0; 
      for (int x=0; x <5; x++) { // loop troguh 
        final+= Harr[x] * rValues[x];  // update 
      }
      return final; 

    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        // handle the different conversion cases
        if (letter >= 'A' &&letter <='Z') {
          // add to letter 
          letter= letter+ 'a' -'A'; 
        }
        if (letter>='a' && letter <='z') {
          //subtract a 
            // and return 
          return letter-'a'; 
        }
        // final return 
          return letter - '0' +26; 
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
