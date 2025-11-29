#include <stdio.h>
#include <math.h>

double calculateRepaymentRecursive(double loan, double interestRate, int years,double installment, double extraPayment, int year, double *totalPaid) 
 {
    if (loan <= 0.0 || years == 0) 
	{
        printf("Year %d: Remaining loan = %.2f\n", year, (loan > 0.0 ? loan : 0.0));
        return loan;
    }

   loan = loan * (1.0 + interestRate);
    double payment = installment + extraPayment;
    if (payment > loan) payment = loan;
	loan -= payment;
    *totalPaid += payment;

    printf("Year %d: Remaining loan = %.2f (paid %.2f)\n", year, (loan > 0.0 ? loan : 0.0), payment);
    return calculateRepaymentRecursive(loan, interestRate, years - 1, installment, extraPayment, year + 1, totalPaid);
}

int main(void)
 {
    double loan = 100000.0;
    double yearlyInterest = 0.05; 
    int years = 3;
    double r = yearlyInterest;
    double payment;
    
    if (r == 0.0) payment = loan / years;
    
    else
	 {
        payment = loan * r / (1.0 - pow(1.0 + r, -years));
    }

    double extraPayment = 0.0;
    double totalPaid = 0.0;

    printf("Loan = %.2f, interest = %.2f, years = %d\n", loan, yearlyInterest, years);
    printf("Using annual installment = %.2f\n\n", payment);

    calculateRepaymentRecursive(loan, yearlyInterest, years, payment, extraPayment, 1, &totalPaid);
    printf("\nTotal paid over %d years = %.2f\n", years, totalPaid);

    return 0;
}

