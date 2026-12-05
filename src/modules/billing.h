#ifndef BILLING_H
#define BILLING_H

// 5.11 Billing and Payment
// 5.12 Order Completion Screen

// bill page : items, quantities, VAT, total, choose a payment method,
// PAY NOW starts the simulated payment.  Returns when the payment is done.
void runBilling();

// completion page : final bill, payment status.
// returns true  = CONTINUE (next order)
//         false = EXIT
bool runOrderComplete();

#endif
