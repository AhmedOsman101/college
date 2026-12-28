package task_2;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;

public class Transaction {
  private String type;
  private double amount;
  private String date;

  public Transaction(String type, double amount) {
    this.type = type;
    this.amount = amount;
    DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
    this.date = LocalDateTime.now().format(formatter);
  }

  public Transaction(String type, double amount, String date) {
    this.type = type;
    this.amount = amount;
    this.date = date;
  }

  String getType() {
    return this.type;
  }
  double getAmount() {
    return this.amount;
  }
  String getDate() {
    return this.date;
  }

  public String toString() {
    return String.format("[%s] %-22s Amount: %.2f", this.date, this.type, this.amount);
  }
}
