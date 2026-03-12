#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Payroll{ // "class" data members (variables) & data functions (how it works);
 //Access Specifiers: public gives access to everyone & private is only limited to the class
public:   //Accessible outside the class to perform payroll calculations

float Get_gross_pay();  // Calculates gross pay (hours x rate), returns float for decimal precision
float Get_PAYE(char PAYE_status); // Calculates PAYE tax based on status being either 'S' or 'C'
float Get_USC(float gross_pay); // Calculates USC using income brackets
float Get_PRSI(); // Calculates PRSI at 4%
float Get_Netpay();// Calculates net pay, AFTER deductions
void Set_name(string n); // Sets the employees name
void Print_payslip(int emp_no, int week); // prints the payslip

private:  //Variables (only accessible via class methods, they are private which ensures security)
           // Can only be accessed through public methods
float dm_PAYE; //Stores calculated PAYE
int dm_Week_no; //Stores week no.
char dm_PAYE_status; //Stores PAYE status ('S' or 'C')
float dm_hours; //Hours worked
float dm_SRCOP; //Standard Rate Cut Off Point
float dm_rate; //Hourly rate
float dm_USC; //Universal Social Charge
float dm_gross; // Stores gross pay
float dm_PRSI; // PRSI deduction
float dm_net_pay; // Net pay after deductions
float dm_tax_credit; // Applied tax credit
int dm_emp_no; // Employee no.
string dm_name; // Employee name

};

float Payroll::Get_gross_pay()
{
    // Prompts user for hours and rate worked

cout<<"Enter Hours Worked: ";
cin>>dm_hours;

if (dm_hours <0)

{
cout<< "Hours worked cannot be negative, - setting to 0. \n";
dm_hours = 0; // If the user inputs a negative number, the hours auto set to 0.
}

cout<<"Enter Hourly Rate: ";
cin>>dm_rate;

if (dm_rate<13.50)// If the user inputs a rate lower than 13.50, the rate auto sets to 13.50

{
cout<< "Hourly rate must be at least €13.50 - setting to €13.50.\n";
dm_rate = 13.50;
}

 //Example of data type conversion, float -> double

double convertedRate = (double) dm_rate; //example of data type conversion
cout<< "Converted rate to double = "<<convertedRate<<endl;

dm_gross = dm_hours * dm_rate; //gross pay = hours x rate
return dm_gross;
}
float Payroll::Get_PAYE(char PAYE_status)

{
    // Determine SRCOP and tax credit based on PAYE status
if (PAYE_status == 'S')
{
dm_SRCOP = 846.15;
dm_tax_credit = 38.46;
}
else if (PAYE_status == 'C')
{
dm_SRCOP = 1019.23;
dm_tax_credit = 72.11;
}
// PAYE calculation - 20% up to SRCOP, 40% on income above SRCOP
if (dm_gross<=dm_SRCOP)
{
dm_PAYE = dm_gross * 0.20;
}
else
{
dm_PAYE = (dm_SRCOP*0.20)+((dm_gross-dm_SRCOP)*0.40);
}
 // Apply tax credit
dm_PAYE-=dm_tax_credit;

// Ensure PAYE is not negative
if(dm_PAYE<0)
dm_PAYE=0;
return dm_PAYE;
}

float Payroll::Get_USC(float gross_pay)

{
//USC calculation based on weekly gross pay brackets
dm_USC = 0;

if (gross_pay <= 231)
{
dm_USC = gross_pay * 0.005;
}

else if (gross_pay > 231 && gross_pay <= 495.38)
{
dm_USC = (gross_pay - 231) * 0.02 + 1.155;
}
else if (gross_pay > 495.38 && gross_pay <= 1347.00)
{
dm_USC = ((gross_pay - 495.38) * 0.03) + 1.155 + 5.287;
}
else
{
dm_USC = (gross_pay - 1347) * 0.08 + 1.155 + 5.287 + 25.54;
}
return dm_USC;
}
float Payroll::Get_PRSI()
{
dm_PRSI = dm_gross * 0.04;
return dm_PRSI;
}
float Payroll::Get_Netpay()
{
dm_net_pay = dm_gross - (dm_PAYE + dm_USC + dm_PRSI);
return dm_net_pay;
}
void Payroll::Set_name(string n)
{
dm_name=n;
}

void Payroll::Print_payslip(int emp_no, int week){
dm_emp_no=emp_no;
dm_Week_no=week;

cout<<" -------------------------------------- "<<endl;
cout<<"|"<<setw(20)<<"        Rathmines IT Services"<<setw(10)<<"|"<<endl;
cout<<"|                                      |"<<endl;
cout<<"|Week No:"<<setw(27)<<dm_Week_no<<"   |"<<endl;
cout<<"|Employee No:"<<setw(23)<<dm_emp_no<<"   |"<<endl;
cout<<"|Name:"<<setw(30)<<dm_name<<"   |"<<endl;
cout<<"|--------------------------------------|"<<endl;
cout<<fixed<<setprecision(2);
cout<<"|Gross Pay:"<<setw(25)<<dm_gross<<"   |"<<endl;
cout<<"|PAYE:"<<setw(30)<<dm_PAYE<<"   |"<<endl;
cout<<"|USC:"<<setw(31)<<dm_USC<<"   |"<<endl;
cout<<"|PRSI:"<<setw(30)<<dm_PRSI<<"   |"<<endl;
cout<<"|--------------------------------------|"<<endl;
cout<<"|Net Pay:"<<setw(27)<<dm_net_pay<<"   |"<<endl;
cout<<" -------------------------------------- "<<endl;
}

int main()

{

Payroll Emp_101;

Emp_101.Set_name("Kim Bloggs");
Emp_101.Get_USC(Emp_101.Get_gross_pay());
Emp_101.Get_PRSI();
Emp_101.Get_PAYE('S');
Emp_101.Get_Netpay();
Emp_101.Print_payslip(101, 48);


cout<<endl;

Payroll Emp_102;

Emp_102.Set_name("Joe Bloggs");
Emp_102.Get_USC(Emp_102.Get_gross_pay());
Emp_102.Get_PRSI();
Emp_102.Get_PAYE('C');
Emp_102.Get_Netpay();
Emp_102.Print_payslip(102, 48);



cout<<endl;

return 0;
}
