#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>



// Struct to store both kind and value in one item
struct Tokens {

    std::string kind;
    std::string value;

};



int main() {


            // vector list of struct
            std::vector<Tokens> tokenlist;  


            std::string source = "*5";
            

                // Grab specified source code
            std::istringstream iss(source);
            char ch;
    


            // GO through source code one character at a time
            while (iss.get(ch)) {
                // skip spaces
                if (std::isspace(ch)) {
                    continue;
                }

            // slice source code into chunks with keywords
            
            if (std::isdigit(ch)) {
                std::string chunk(1, ch);

                // look at next character
                while (std::isdigit(iss.peek())) {
                    iss.get(ch);
                    chunk += ch;

                }

                // variable to use in vector list
                Tokens t;
                t.kind = "NUMBER";
                t.value= chunk;
                tokenlist.push_back(t);

            }
            
            // Compare to operators
            else if ( (ch == '+' || ch == '*') ) {
                // store operator to chunk
                std::string chunk(1, ch);

                Tokens t;
                t.kind = "OPERATOR";
                t.value= chunk;
                tokenlist.push_back(t);

                
            }

            // get the character not specified above, and print as OTHER
            else {
                std::string chunk(1, ch);
                Tokens t;
                t.kind = "OTHER";
                t.value = chunk;
                tokenlist.push_back(t);

            }


                

        }


        // shift through vector list to find specific operators in order
        for (size_t i = 0; i < tokenlist.size(); ++i) {
            if (tokenlist[i].value == "*") {
                if (i > 0 && i + 1 < tokenlist.size())
                
            {
                // Looks at neighbouring values of * operator and calculates, then replaces


                 auto left = std::stod(tokenlist[i - 1].value);
                 auto right = std::stod(tokenlist[i + 1].value);
                 int result = left * right;
                
                 tokenlist.erase( tokenlist.begin() + (i));
                 tokenlist.erase( tokenlist.begin() + (i));
                

                 tokenlist[i - 1].value = std::to_string(result);
                 
                 --i;
                
            }

        }
                
    }


        for (size_t i = 0; i < tokenlist.size(); ++i) {
            if (tokenlist[i].value == "+") {
                if (i > 0 && i + 1 < tokenlist.size())
            {
                // Looks at neighbouring values of * operator and calculates, then replaces
                 auto left = std::stod(tokenlist[i - 1].value);
                    
                 
                 auto right = std::stod(tokenlist[i + 1].value);
                 int result = left + right;

                 tokenlist.erase( tokenlist.begin() + (i));
                 tokenlist.erase( tokenlist.begin() + (i));                


                 tokenlist[i - 1].value = std::to_string(result);

                 --i;
            }
        } 
        
    } 
            






    for (std::size_t i = 0; i < tokenlist.size(); ++i ) {
                        std::cout << "[" << i << "]\n" 
                                << "Type: " << tokenlist[i].kind << std::endl
                                << "Value: " << tokenlist[i].value << std::endl;
                            }

}
