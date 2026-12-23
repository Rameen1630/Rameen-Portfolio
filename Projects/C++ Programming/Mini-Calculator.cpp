#include<iostream>                  //used for input and output operations
#include<cmath>                    //used to perform mathematical functions built in already
#include<iomanip>                  //used for setting the precision of point numbers
#include<Windows.h>                //used to code different color text options
using namespace std;
double power_loop()               //function to calculate power function
{
    double b;                     //b for the base and e for the exponent (power)
    int e;
    cout << "Enter Base: ";        //input b nad e from user
    cin >> b;
    cout << "Enter Exponent: ";
    cin >> e;
    if (e < 0 || e > 4)             //condition if the power is negative and greater than 4
    {                                              //it will give math error because no power is calculated of any negative number and also not greater than 4 
        cout << "Exponent is out of bounds. The exponent should be between 0 and 4." << endl;         //beacuse in this calcultor it is limited power option 
        return -1;                    //retyrn the value 
    }
    double r = 1;                      //r is for the result to be calculated
    for (int i = 0; i < e; i++)                   //for loop used to caculate power one by one
    {
        r *= b;                       //formula to calculate power
    }
    cout << b << " raised to the power of " << e << " is: " << r << endl;            //display the result    
}
double factorial(int n)                       //function to perform operation of factorial 
{
    if (n == 0 || n == 1)                    //condition if the number n is 0 or 1 
    {
        return 1;               //return the value
    }
    return n * factorial(n - 1);              //return the value of factorial to display
}
void arithmetic()                            //function to perform basic arithmetic operations
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);           //used for color code text
    SetConsoleTextAttribute(h, 10);
    int operation;                            //take variable for users choice and num1 and 2 for calculations
    double num1, num2;
    do
    { 
    cout << "\nArithmetic Operations:\n";
    cout << "1. Addition\n";
    cout << "2. Subtraction\n";
    cout << "3. Multiplication\n";
    cout << "4. Division\n";
    cout << "5. Percentage\n";
    cout << "6. Square Root\n";
    cout << "7. Power\n";
    cout << "8. Factorial\n";
    cout << "9. Cube Root\n";
    cout << "10. Exit\n";
    cout << "Enter the operation number: ";
    cin >> operation;                               //input user's choice of operation
        switch (operation)
        {
        case 1:
            cout << "Enter two numbers: ";                   //input 2 numbers for addition
            cin >> num1 >> num2;
            cout << "Result: " << num1 + num2 << endl;       //add them and display the result
            break;
        case 2:
            cout << "Enter two numbers: ";              //input 2 numbers for subtraction 
            cin >> num1 >> num2;
            cout << "Result: " << num1 - num2 << endl;    //subtract them and display the result
            break;
        case 3:
            cout << "Enter two numbers: ";               //input 2 numbers for multiplication
            cin >> num1 >> num2;
            cout << "Result: " << num1 * num2 << endl;         //multiply both numbers nad display the result
            break;
        case 4:
            cout << "Enter two numbers: ";             //input two numbers for division
            cin >> num1 >> num2;
            if (num2 != 0)                           //condition if number 2 is not 0 
                cout << "Result: " << num1 / num2 << endl;           //divide them and display
            else                                     //condition if number 2 is 0 so division not posssible math error
                cout << "Error: Division by zero.\n";
            break;
        case 5:
            cout << "Enter the obtained number: ";        //input number obtained 
            cin >> num1;
            cout << "Enter the total number: ";             //input total number
            cin >> num2;
            cout << "Result: " << (num1 / num2) * 100 << "%" << endl;         //caculate percentage of it 
            break;
        case 6:
            cout << "Enter the number: ";            //input number from user
            cin >> num1;
            if (num1 >= 0)                           //condition if number is positive
                cout << "Result: " << sqrt(num1) << endl;               //calculate square root used from cmath libaray
            else                                     //condition if the number is negative
                cout << "Error: Negative number.\n";
            break;
        case 7:
            power_loop();                     //call the power function to be calculated
            break;
        case 8:
            int n;                                     //n for number 
            cout << "Enter a non-negative integer: ";       //input number
            cin >> n;
            if (n >= 0)                                           //condition if the num se positive
                cout << "Result: " << factorial(n) << endl;              //used to calculate factorial of a number dso call its function
            else                                 //case if the number is negative
                cout << "Error: Factorial of a negative number.\n";
            break;
        case 9:
            cout << "Enter the number: ";                      //input number for finding its cube root
            cin >> num1;
            cout << "Result: " << cbrt(num1) << endl;                  //used from cmath libaray to calculate cube roots
            break;
        case 10:
            cout << "Exiting From Arithmetic Functions..."<< endl;
            break;
        default:
            cout << "Invalid operation.\n";
        }
    } while (operation != 10);
    SetConsoleTextAttribute(h, 14);
}
void exponent()                   //function to calculate exponent values
{
    double x;
    cout << "Enter the value of x to calculate e^x: ";           //input value of power on e to be calculate
    cin >> x;
    double sum = 1.0;                          //sum for result value and term for caculated power
    double term = 1.0;
    int n = 1;                           //set number(n) to 1 for power calculation
    while (term > 1e-15)
    {
        term *= x / n;                       //formula to calculate power
        sum += term;                          //formula to calculate total result
        n++;
    }
    cout << "The value of e^" << x << " using Taylor series is: " << sum << endl;
    double result = exp(x);                       //used from cmath libarary to calculate the exponent of the given function
    cout << "The value of e^" << x << " using built-in exp() function is: " << result << endl;
}
void logarithmic()                                          //function to calculate logarithmic function 
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //code to color printed text
    SetConsoleTextAttribute(h, 10);
    int operation;                                     //operation to give choice
    double num1, num2;                                //num1 and num2 to calculate functions
    do
    {
    cout << "\nLogrithmic Functions:\n";
    cout << "1. Logarithm (log base 10)\n";
    cout << "2. Natural Logarithm (ln)\n";
    cout << "3. Exponential (e^x)\n";
    cout << "4. Exit\n";
    cout << "Enter the operation number: ";
    cin >> operation;
        switch (operation)
        {
        case 1:
            cout << "Enter the number: ";                 //input number from user
            cin >> num1;
            if (num1 > 0)                               //condition so that the num should be non negative to be calculated
                cout << "Result: " << log10(num1) << endl;              //used from the cmath libraray to calculate log values
            else                                   //else case when number num is negative number
                cout << "Error: Logarithm of non-positive number.\n";
            break;
        case 2:
            cout << "Enter the number: ";                    //input number
            cin >> num1;
            if (num1 > 0)                                  //condition so that the num should be non negative to be calculated
                cout << "Result: " << log(num1) << endl;            //used from the cmath libraray to calculate log values
            else                     //else case when number num is negative number
                cout << "Error: Logarithm of non-positive number.\n";
            break;
        case 3:
            exponent();
            break;
        case 4:
            cout << "Exiting From The Logarthmic Functions..." << endl;
            break;
        default:
            cout << "Invalid operation.\n";
        }
    } while (operation != 4);
    SetConsoleTextAttribute(h, 14);
}
void trignometric()                            //function to calculate trignometric functions
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
    SetConsoleTextAttribute(h, 3);
    int choice;
    do
    {
    cout << " Here is trignometric function :\n";
    cout << "1: Cosine  :\n";
    cout << "2: Sine    :\n";
    cout << "3: Tangent :\n";
    cout << "4: Exit\n";                          //choice to be entered by user 
    double angle, radians;
    double sine, cosine, tangent;
    cout << " Enter your choice you want :\n";
    cin >> choice;
        switch (choice)
        {
        case 1: {
            SetConsoleTextAttribute(h, 3);                     //color code
            cout << "Angle must be in degress :\n";                   //input angle from user
            cin >> angle;
            radians = angle * M_PI / 180.0;                  //formula of converting angle (degrees) into radians to calculate the value
            cout << "In Radians It Is: " << radians << endl;
            cosine = cos(radians);                          //formula to calculate cos function
            if (fabs(cosine) < 1e-9) {                       //used to return absolute value of the point number 
                cosine = 0.0;
            }
            cout << "Cosine" << "(" << angle << ") = " << cosine << endl;
            break;
        }
        case 2: {
            SetConsoleTextAttribute(h, 3);             //color code
            cout << "Angle must be in degress :\n";
            cin >> angle;
            radians = angle * M_PI / 180.0;                  //formula of converting angle (degrees) into radians to calculate the value
            cout << "In Radians It Is: " << radians << endl;
            sine = sin(radians);                              //formula to calculate sine function
            cout << "Sine" << "(" << angle << ") = " << sine << endl;
            break;
        }
        case 3:
        {
            SetConsoleTextAttribute(h, 3);              //color code
            cout << "Angle must be in degress :\n";
            cin >> angle;
            radians = angle * M_PI / 180.0;                     //formula of converting angle (degrees) into radians to calculate the value
            cout << "In Radians It Is: " << radians << endl;
            if (angle == 90)
            {                                //condition when angle is 90 in tan it is not define it is an math error
                cout << " Math Error ! " << endl;
                break;
            }
            tangent = tan(radians);                              //formula to calculate tan function
            cout << "Tangent" << "(" << angle << ") = " << tangent << endl;
            break;
        }
        case 4:
        {
            cout << "Exiting From Trignometric Functions..." << endl;
            break;
        }
        default:
        {
            cout << "Invalid Entry !" << endl;
            break;
        }
        }
    } while (choice != 4);
    SetConsoleTextAttribute(h, 14);
}
void interst()                                 //function to calculate interst
{
    double p;                            //p is for principle amount
    double r;                             //r is the annual interest rate
    double t;                             //t is the time period 
    double si = 0;                        //si is for simple interest
    double ci = 0;                         //ci is for compound interest
    int c;                              //c is for choice given to user
    do
    {
    cout << "\n1. Simple Interest" << endl;
    cout << "2. Compound Interst" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter Your Choice:";
    cin >> c;
    if (c == 1 || c == 2)
    {
        cout << "Enter Principle Amount:";              //take input p,r,t
        cin >> p;
        cout << "Annual Interst Rate(decimal form):";
        cin >> r;
        cout << "Time Period(in years):";
        cin >> t;
    }
        if (c == 1)                      //condition to calculate simple interest
        {
            si = (p * r * t) / 100;             //formula of simple interest
            cout << "Calculated Simple Interest is:" << si << endl;
        }
        else if (c == 2)                    //condition to calculate compound interset
        {
            ci = p * pow((1 + r / 100), t) - p;             //formula to calculate compound interest
            cout << "Calculated Compound Interest:" << ci << endl;
        }
        else if (c == 3)
        {
            cout << "Exiting From Interest Functions..." << endl;
        }
        else
        {
            cout << "INVALID!" << endl;
        }
    } while (c != 3);
}
void loan()                                      //function to calculate loan
{                                                       //m is for months and mr is for monthlyrate and e is for emi to be calculated
    int t, m;                                        //t is for loan terms in years and p is for principle loan amount and a is for annual interest rate 
    double p, a, e, mr;
    cout << "Enter Principle Loan Amount: ";               //take input p,a,t
    cin >> p;
    cout << "Enter Annual Interest Rate (in percentage): ";
    cin >> a;
    cout << "Enter Loan Terms (in years): ";
    cin >> t;
    mr = (a / 100) / 12;                        //formula to calculate monthlyrate 
    m = t * 12;                                  //formula to calculate months
    e = (p * mr * pow(1 + mr, m)) / (pow(1 + mr, m) - 1);                    //formula using function of pow to calculate the emi loan payment 
    cout << "The Calculated Loan Payment (EMI) Is: " << e << endl;
}
void investment()                              //function to caculate investment
{                                         //p is for principle amount and a is for annual rate 
    double p, a;                                //t is for times compounded and y is for years for it
    int t, y;
    cout << "Enter Principle Amount: ";          //take input p,a,t,y
    cin >> p;
    cout << "Enter Annual Rate: ";
    cin >> a;
    cout << "Enter Times Compounded: ";
    cin >> t;
    cout << "Enter Years: ";
    cin >> y;                                                //f is the result
    double f = p * pow(1 + (a / t), t * y);                  //formula to calculate investement
    cout << "The Future Value (investment) Is: " << f << endl;              //cout the result
}
void tax()                          //function to calculate tax
{
    double a, r;                     //a is for price of product nad r is for sales tax rate
    int c;                           //c is for choice to be entered by user
    double st = 0.0;                     //st is for the sales tax to be calculated
    double it = 0.0;                       //it is for the income tax to be calculated
    do
    {
    cout << "1. Sales Tax" << endl;
    cout << "2. Income Tax" << endl;
    cout << "3. Exit" << endl;
    cout << "Give Your Choice: ";
    cin >> c;
        if (c == 1)                           //condition to calculate sales tax
        {
            cout << "Enter Price Of Product: ";          //input (a)amount and (r)sales tax
            cin >> a;
            cout << "Enter Sales Tax Rate (in percentage): ";
            cin >> r;
            st = a * (r / 100);                        //formula to calculate (r)sales tax
            cout << fixed << setprecision(2);                //function used to print fixed number of decimal places in the output of the code
            cout << "The sales tax on a $" << a << " item at " << r << "% tax rate is: $" << st << endl;
        }
        else if (c == 2)                      //condition to calculate income tax
        {
            double tr;
            cout << "Enter Your Annual Income:";                  //input (a)annual income 
            cin >> a;
            cout << "Enter the tax rate (in percentage): ";
            cin >> r;                                            //(r)tax rate in percentage input from user
            it = a * (r / 100);                                  //formula to calculate income tax
            cout << fixed << setprecision(2);                                  //function used to print fixed number of decimal places in the output of the code
            cout << "Your income tax for an income of $" << a << " is: $" << it << endl;
        }
        else if (c == 3)
        {
            cout << "Exiting From Tax Functions..." << endl;
        }
        else
        {
            cout << "INVALID!";
        }
    } while (c != 3);
}
void currency()                               //function to convert currencies
{
    int c;                         //c is for choice given to the user
    double x, y;           //x for amount to be converted and y is the converted amount
    do
    {
    cout << "\n1. USD($) To PKR(RS)" << endl;
    cout << "2. PKR(RS) To USD($)" << endl;
    cout << "3. GBP(£) To PKR(RS)" << endl;
    cout << "4. PKR(RS) To GBP(£)" << endl;
    cout << "5. USD($) To GBP(£)" << endl;
    cout << "6. GBP(£) To USD($)" << endl;
    cout << "7. Exit" << endl;
    cout << "Enter Your Choice:";
    cin >> c;
    if(c == 1 ||c == 2|| c == 3||c == 4||c == 5||c == 6)
        if (c == 1)                          //convert currencies according tpo the user's choice entered
        {
            y = x * 280;                           //formula to convert dollars to pakistani rupees
            cout << "The Amount In PKR(RS) Is: " << y << " RS" << endl;
        }
        else if (c == 2)
        {
            y = x / 280;                           //formula to convert pakistani rupees to dollars
            cout << "The Amount In USD($) Is: " << y << " $" << endl;
        }
        else if (c == 3)
        {
            y = x * 350;                           //formula to convert pounds to pakistani rupees
            cout << "The Amount In PKR(RS) Is: " << y << " RS" << endl;
        }
        else if (c == 4)
        {
            y = x / 350;                           //formula to convert pakistani rupees to pounds
            cout << "The Amount In GBP(£) Is: " << y << " £" << endl;
        }
        else if (c == 5)
        {
            y = x * 1.33;                           //formula to convert dollars to pounds
            cout << "The Amount In USD($) Is: " << y << " $" << endl;
        }
        else if (c == 6)
        {
            y = x * 0.75;                           //formula to convert pounds to pakistani rupees
            cout << "The Amount In GBP(£) Is:" << y << " £" << endl;
        }
        else if (c == 7)
        {
            cout << "Exiting From Currency Conversion Function.." << endl;
        }
        else
        {
            cout << "INVALID!" << endl;
        }
    } while (c != 7);
}
void financial()                                          //function to calculte finanacial calculations
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);             //code to color text change
    SetConsoleTextAttribute(h, 12);
    char c;        //c for choice
    do
    {
    cout << "\nA: Interest Calculations" << endl;
    cout << "B: Loan & Mortagage Calculations" << endl;
    cout << "C: Investment Calculations" << endl;
    cout << "D: Tax Calculations" << endl;
    cout << "E: Currency Conversions" << endl;
    cout << "F: Exit " << endl;
    cout << "Give Your Choice:";
    cin >> c;
        switch (c)                            //call all the functions in financial calculations according to user's choice
        {
        case 'A':
            interst();
            break;
        case 'B':
            loan();
            break;
        case 'C':
            investment();
            break;
        case 'D':
            tax();
            break;
        case 'E':
            currency();
            break;
        case 'F':
            cout << "Exiting From The Financial Calculations..." << endl;
            break;
        default:
            cout << "INVALID CHOICE." << endl;
            break;
        }
    } while (c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == 'E' || c != 'F');
    SetConsoleTextAttribute(h, 14);
}
void constant()                            //function to calculate constant integration
{
    double c;                                         //c is for constant number en etered by the user
    cout << "Enter The Constant Value (c): ";
    cin >> c;
    cout << "Integral of constant " << c << ": " << c << " * x + C" << endl;             //formula of integration calculated
}
void power()                                //function to calculate power 
{
    double n;                                  //n is the exponent input from the user
    cout << "Enter the exponent (n): ";
    cin >> n;
    if (n != -1)                                //condition applied it power is not -1
    {
        cout << "Integral of x^" << n << ": (x^" << (n + 1) << ") / (" << (n + 1) << ") + C" << endl;                //formula to calculate the power
    }
    else
    {
        cout << "Integral of x^-1 is ln|x| + C" << endl;
    }
}
void sine()                                          //function for sine integration and in below calculations r is used for result
{
    double a;                                   // Take input for the (a)angle (in degrees) inside the function
    cout << "Enter the angle (in degrees) for sin(x): ";
    cin >> a;                                          // Convert (a)angle from degrees to (rad)radians for calculation
    double rad = a * (M_PI / 180.0);          // M_PI is the constant for Pi     // The integral of sin(x) is -cos(x)
    double r = -cos(rad) + cos(0);                                               //integral from 0 to angle
    cout << "The integral of sin(x) from 0 to " << a << " degrees is: " << r << endl;
}
void cosine()                                          //function for cosine integration
{
    double a;                                     // Take input for the (a)angle (in degrees) inside the function
    cout << "Enter the angle (in degrees) for cos(x): ";
    cin >> a;                                       // Convert (a)angle from degrees to (rad)radians
    double rad = a * (M_PI / 180.0);               // The integral of cos(x) is sin(x)
    double r = sin(rad) - sin(0);                   // integral from 0 to angle
    cout << "The integral of cos(x) from 0 to " << a << " degrees is: " << r << endl;
}
void tangent()                                       //function for tangent integration
{
    double a;                                          // Take input for the (a)angle (in degrees) inside the function
    cout << "Enter the angle (in degrees) for tan(x): ";
    cin >> a;                                        // Convert (a)angle from degrees to (rad)radians for calculation
    double rad = a * (M_PI / 180.0);                 // The integral of tan(x) is -ln|cos(x)|
    // tan(x) is undefined for certain values (like 90, 270 degrees, etc.)
    if (cos(rad) == 0) {
        cout << "The integral of tan(x) from 0 to " << a << " degrees is undefined (cos(x) = 0 at this point)." << endl;
    }
    else {
        double r = -log(fabs(cos(rad))) + log(fabs(cos(0)));            //integral from 0 to angle
        cout << "The integral of tan(x) from 0 to " << a << " degrees is: " << r << endl;
    }
}
void exponential()                                    //function for exponential function
{
    cout << "Integral of e^x: e^x + C" << endl;
}
void integration()                                 //function to be called for integration functions
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 12);
    char c;                                            //c is for choice entered by the user
    do
    {
    cout << "\nA: Constant Rule" << endl;
    cout << "B: Power Rule" << endl;
    cout << "C: Sine Function" << endl;
    cout << "D: Cosine Function" << endl;
    cout << "E: Tangent Function" << endl;
    cout << "F: Exponential Function" << endl;
    cout << "G: Exit " << endl;
    cout << "Give Your Choice:";
    cin >> c;
        switch (c)                                     //call the all functions accordinly to the user's choice
        {
        case 'A':
            constant();
            break;
        case 'B':
            power();
            break;
        case 'C':
            sine();
            break;
        case 'D':
            cosine();
            break;
        case 'E':
            tangent();
            break;
        case 'F':
            exponential();
            break;
        case 'G':
            cout << "Exiting From Integration Functions..." << endl;
            break;
        default:
            cout << "INVALID CHOICE!" << endl;
            break;
        }
    } while (c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == 'E' || c == 'F' || c != 'G');
    SetConsoleTextAttribute(h, 14);
}
void conversion()                     //function to convert units
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 3);
    double m, num;
    int choice;
    do
    {
    cout << "Here is  table of unit conversion \n";
    cout << " 1: meter to centimeter :\n";
    cout << " 2: centimeter to meter :\n";
    cout << " 3: milimeter to meter  :\n";
    cout << " 4: meter to milimeter  :\n";
    cout << " 5: kilogram to gram    :\n";
    cout << " 6: gram to kilogram    :\n";
    cout << "7: Exit \n";
    cout << "Enter Your Choice: " << endl;
    cin >> choice;
    SetConsoleTextAttribute(h, 3);
        switch (choice) {
        case 1: {
            cout << " Meter to centimeter :\n ";
            cin >> m;                           //m is for input in meters
            num = m * 100;                     //formula for converting to centimeters
            cout << num;                       //num is for result
            break;
        }
        case 2: {
            cout << " Centimeter to meter :\n ";
            cin >> m;                          //m is for input in centimeters
            num = m / 100;                      //formula to convert to meters
            cout << " In meters " << num << endl;                //num is the result
            break;
        }
        case 3: {
            cout << " Milimeter to meter :\n";           //m is for input in milimeter
            cin >> m;
            num = m / 1000;                        //formula to convert in meter
            cout << num << endl;                            //num is for result
            break;
        }case 4: {
            cout << " Meter to milimeter :\n ";
            cin >> m;                                 //m is for input in meter 
            num = m * 1000;                              //formula to convert in millimeter
            cout << num << endl;                             //num is for result
            break;
        }case 5: {
            cout << " Kilogram to gram :\n ";
            cin >> m;                                 //m is for input in kilogram
            num = m * 1000;                            //formula to convert in grams
            cout << num << endl;                                //num is for result
            break;
        }case 6: {
            cout << " Gram to kilogram :\n ";
            cin >> m;                                //m is for input in gram
            num = m / 1000;                         //formula to convert in kilograms
            cout << num << endl;                             //num is for result
            break;
        }
        case 7: {
            cout << "Exiting From Unit Conversions Functions..."<<endl;
            break;
        }
        default: {
            cout << " Invalid " << endl;
            break;
        }
        }
    } while (choice != 7);
    SetConsoleTextAttribute(h, 14);
}
void radius()                    //function to caalculate radius
{
    double d;                    //d is for diameter and r is for radius
    double r;
    cout << "Give Diameter Of Circle: ";
    cin >> d;
    r = d / 2;                     //formula of radius
    cout << "The Radius Is: " << r << endl;
}
void area()                       //function to calculate area
{
    double r, a;                  //r is for radius and a is for area
    cout << "Give Radius Of Circle: ";
    cin >> r;
    a = M_PI * (r * r);                  //formula of area
    cout << "The Area Of Circle Is: " << a << endl;
}
void circumference()                //function to calculate circumference
{                                        //r is for radius and c is for circumference
    double r, c;
    cout << "Give Radius Of Circle: ";
    cin >> r;
    c = 2 * M_PI * r;                  //formula of circumference
    cout << "The Circumference Is: " << c << endl;
}
void diameter()             //function to calculate diamneter
{
    double r, d;                        //r is for radius and di is for diameter
    cout << "Give Radius Of Circle: ";
    cin >> r;
    d = 2 * r;                  //formula of daimeter
    cout << "The Diameter Is: " << d << endl;
}
void circle()                 //function to perform operations of cirle
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 13);
    int c;
    do
    {
    cout << "\nWhat Do You Want To Calculate?" << endl;
    cout << "1. Radius" << endl;
    cout << "2. Area" << endl;
    cout << "3. Diameter" << endl;
    cout << "4. Circumference" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter Your Choice: ";
    cin >> c;                      //c is for choice to be entered
        switch (c)                    //call all the functions according to user's choice
        {
        case 1:
            radius();
            break;
        case 2:
            area();
            break;
        case 3:
            diameter();
            break;
        case 4:
            circumference();
            break;
        case 5:
            cout << "Exiting From Circle Functions..." << endl;
            break;
        default:
            cout << "INVALID CHOICE!" << endl;
        }
    } while (c != 5);
    SetConsoleTextAttribute(h, 14);
}
void display()                      //function to display the mainmenu
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 14);
    char c;
    do
    {
    cout << "===================================" << endl;
    cout << "          MINI CALCULATOR          " << endl;
    cout << "===================================" << endl;
    cout << "A: Arithmetic (basic) Operations" << endl;
    cout << "B: Trignometric Functions" << endl;
    cout << "C: Logarithmic Functions" << endl;
    cout << "D: Financial Calculations" << endl;
    cout << "E: Unit Conversion" << endl;
    cout << "F: Integration Functions" << endl;
    cout << "G: Circle Properties" << endl;
    cout << "H: Exit From The Calculator" << endl;
    cout << "Enter Your Choice:";
    cin >> c;                     //c is for choice to be entered
        switch (c)
        {                            //call all the functions on the choices of user entered
        case 'A':
            arithmetic();
            break;
        case 'B':
            trignometric();
            break;
        case 'C':
            logarithmic();
            break;
        case 'D':
            financial();
            break;
        case 'E':
            conversion();
            break;
        case 'F':
            integration();
            break;
        case 'G':
            circle();
            break;
        case 'H':
            cout << "Exiting The Program....." << endl;
            break;
        default:
            cout << "INVALID CHOICE!" << endl;
        }
    } while (c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == 'E' || c == 'F' || c == 'G' || c != 'H');
}
int main()
{
    while (1 == 1)            //condition applied so that the code runs forever
    {
        display();            //call the display function to perform all functions
    }
    return 0;
}