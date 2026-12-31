#include <iostream>
#include <limits>
#include <cmath>


// Configuration
const float arm1len = 25.0f;
const float arm2len = 25.0f;
const float armRange = arm1len+arm2len;
// Functions
float cosine_calculation(const float input1,const float input2) {
    return ((arm1len*arm1len)+(input1*input1)-(input2*input2))/(2.0f*arm1len*input1);
}
float acos_clamped(const float input) {
    if (input<-1.0f) {
        return acos(-1.0f);
    } if (input>1.0f) {
        return acos(1.0f);
    }
    return acos(input);
}
float to_degrees(const float input) {
    double pi = 2.0f*acos(0.0f);
    return input*(180.0f/pi);
}
float inquire_number(const char* letter) {
    while (true) {
        float input;
        std::cout << letter << " >> ";
        if (std::cin >> input) {
            if ((abs(input)<=armRange)) {
                return input;
            }
            std::cout << "Outside of range "  << armRange << "\n";
            continue;
         }
        std::cout << "Incorrect type. (Must be float) \n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }
}

void main()
{
    std::cout << "Please input X Y Z individually \n";
    const float X = inquire_number("X");
    const float Y = inquire_number("Y");
    const float Z = inquire_number("Z");

    const float lineXY = hypot(X,Y);
    const float turnXY = to_degrees(std::atan2(Y,X));

    const float lineZ = hypot(Z,lineXY);
    if (lineZ>armRange){
        std::cerr << "(Position '" << lineZ << "' Is beyond range!) \n";
    }

    const float elbowTurn = to_degrees(acos_clamped(cosine_calculation(arm2len,lineZ)));

    const float heightOffset = atan2(Z,lineXY);
    const float shoulderOffset = acos_clamped(cosine_calculation(lineZ,arm2len));
    const float shoulderTurn = to_degrees(heightOffset+shoulderOffset);
    std::cout <<"Base turn is "<< turnXY <<" Degrees\n";
    std::cout << "Elbow turn is "<<elbowTurn<<" Degrees\n";
    std::cout << "Shoulder Turn is " << shoulderTurn << " Degrees\n";
}