#pragma once
#include "Order/Checkout.h"
#include <ostream>

void renderCheckoutReport(std::ostream& out, const CheckoutResult& result);
