package task_2;

public class SavingsAccount extends BankAccount {
  private double interestRate; // percentage, e.g., 5.0 for 5%

  // Constructor with default interest rate
  public SavingsAccount(String accountNumber, Customer owner, double initialBalance) {
    this(accountNumber, owner, initialBalance, 5.0);
  }

  // Overloaded constructor with custom interest rate
  public SavingsAccount(String accountNumber, Customer owner, double initialBalance, double interestRate) {
    super(accountNumber, owner, initialBalance);
    this.interestRate = interestRate >= 0 ? interestRate : 0.0;
  }

  public double getInterestRate() {
    return interestRate;
  }

  public void setInterestRate(double interestRate) {
    if (interestRate >= 0) {
      this.interestRate = interestRate;
    }
  }

  @Override
  public String getAccountType() {
    return "Savings Account";
  }

  @Override
  public boolean canWithdraw(double amount) {
    return amount > 0 && amount <= getBalance();
  }

  @Override
  public boolean withdraw(double amount) {
    if (amount <= 0) {
      System.out.println("Withdrawal amount must be greater than zero.");
      return false;
    }
    if (!canWithdraw(amount)) {
      System.out.println("Insufficient balance in savings account.");
      return false;
    }
    setBalance(getBalance() - amount);
    addTransaction("Withdrawal", amount);
    return true;
  }

  @Override
  public void displayDetails() {
    super.displayDetails();
    System.out.printf("Interest Rate  : %.2f%%%n", interestRate);
    System.out.println("--------------------------------");
  }
}
