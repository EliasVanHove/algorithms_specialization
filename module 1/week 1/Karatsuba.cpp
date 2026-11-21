#include "Karatsuba.hpp"
#include <iostream>
#include <fstream>
#include <cstring>
#include <algorithm>
#include <iterator>
std::vector<std::string> read_file(std::string fn){
    std::ifstream infile(fn);
    std::string line;
    std::vector<std::string> numbers;
    while(std::getline(infile, line)){
        int pos = line.rfind(' ');
        std::string numbers_string = line.substr(pos+1);
        numbers.push_back(numbers_string);
    }
    return numbers;
}

BigNum from_string(const std::string& number_string){
    BigNum number_vector;
    for(int i=0; i<number_string.length(); i++){
        number_vector.push_back(number_string[i] - '0');
    }
    return number_vector;
};

std::string to_string(const BigNum& number_vector){
    std::string number_string;
    for(int i=0; i<number_vector.size(); i++){
        number_string += static_cast<char>(number_vector[i] + '0');
    }
    return number_string;
};

std::pair<BigNum, BigNum> split_number(const BigNum& number_vector, int split){
    BigNum a;
    BigNum b;
    int n=number_vector.size();
    for(int i=0; i<n; i++){
        if(i<n-split){
            a.push_back(number_vector[i]);
        }
        else{
            b.push_back(number_vector[i]);
        }
    }
    std::pair<BigNum, BigNum> result;
    result.first = a;
    result.second = b;

    return result;
};

BigNum add(BigNum n1, BigNum n2){
    int next = (0 - 0%10)/10;
    int g1 = 0;
    int g2 = 0;
    int g1g2_next = g1 + g2 + next;
    BigNum result;
    for(int i=0; i<std::max(n1.size(), n2.size()); i++){
        if(i<n1.size()){
            g1 = n1[n1.size() - 1 - i];}
        else{
            g1 = 0;
        }
        if(i<n2.size()){
            g2 = n2[n2.size() - 1 - i];}
        else{
            g2 = 0;
        }
        g1g2_next = g1 + g2 + next;
        result.push_back(g1g2_next%10);
        // std::cout<<"g1 is "<< g1 <<" g2 is "<<g2 <<" next is "<<next << " result is"<<g1g2_next%10<<std::endl;
        next = (g1g2_next-g1g2_next%10)/10;
    }

    if(next>0){
        result.push_back(next);
    }

    std::reverse(result.begin(), result.end());
    return result;
}

bool is_lower(BigNum n1, BigNum n2){
    if(n1.size() == n2.size()){
        for(int i=0; i<n1.size(); i++){
            if(n2[i]>n1[i]){
                return true;
            }
            else if(n1[i]>n2[i]){
                return false;
            }
        }
        return false;
    }
    
    else if(n1.size()>n2.size()){
        return false;
    }

    else{
        return true;
    }
}

BigNum substract(BigNum n1, BigNum n2){
    int s1 = n1.size();
    int s2 = n2.size();
    BigNum temp;
    if(is_lower(n1, n2)){
        std::cout<<"swapping n1 and n2, the first one must be larger than the second one"<<std::endl;
        temp = n1;
        n1 = n2;
        n2 = temp;
        s1 = n1.size();
        s2 = n2.size();
    }
    int g1;
    int g2;
    int current_number = 0;
    BigNum res;
    for(int i=0; i<std::max(s1, s2); i++){
        if(i<s1){
            g1 = n1[s1-1-i];
        }
        else{
            g1=0;
        }
        if(i<s2){
            g2 = n2[s2-1-i];
        }
        else{
            g2=0;
        }
        current_number = g1 - g2;
        if(current_number<0){
            current_number+=10;
            n1[s1-1-i-1]-=1;
        }
        res.push_back(current_number);
    }
    std::reverse(res.begin(), res.end());
    return res;

}

BigNum multiply(BigNum n, int number){
    int next = (0 - 0%10)/10;
    int g1 = 0;
    int g1number_next = g1 * number + next;
    BigNum result;
    for(int i=0; i<n.size(); i++){
        g1 = n[n.size()-1-i];
        g1number_next = g1 * number + next;
        result.push_back(g1number_next%10);
        next = (g1number_next-g1number_next%10)/10;
    }
    if(next>0){
        result.push_back(next);
    }

    std::reverse(result.begin(), result.end());
    return result;
}

BigNum karatsuba(const BigNum& n1, const BigNum& n2){
    int s1 = n1.size();
    int s2 = n2.size();
    std::pair<BigNum, BigNum> ab_pair;
    std::pair<BigNum, BigNum> cd_pair;
    
    if(s1 == 1){
        return multiply(n2, n1[0]);
    }

    else if(s2==1){
        return multiply(n1, n2[0]);
    }

    else{
        int split = std::min(  int(n1.size()/2), int(n2.size()/2) );
        ab_pair = split_number(n1, split);
        cd_pair = split_number(n2, split);
        
        BigNum ac_prod=karatsuba(ab_pair.first, cd_pair.first);
        BigNum bd_prod=karatsuba(ab_pair.second, cd_pair.second);

        BigNum a_plus_b = add(ab_pair.first, ab_pair.second);
        BigNum c_plus_d = add(cd_pair.first, cd_pair.second);
        BigNum ab_cd=karatsuba(a_plus_b, c_plus_d);


        BigNum ad_plus_bc = substract(substract(ab_cd, ac_prod),bd_prod);

        ac_prod.insert(ac_prod.end(), 2*split, 0);
        ad_plus_bc.insert(ad_plus_bc.end(), split, 0);

        return add( add(ac_prod, ad_plus_bc), bd_prod);



    }

    return n1;
};