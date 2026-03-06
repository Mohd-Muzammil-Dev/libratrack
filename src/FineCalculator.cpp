#include "FineCalculator.h"
#include <algorithm>
#include <numeric>

double FineCalculator::getDailyRate() const {
    return 0.25;
}

double FineCalculator::calculateFine(const Loan& loan) const {
    int overdue_days = loan.getDaysOverdue();
    if (overdue_days <= 0) return 0.0;

    int billable_days = overdue_days - GRACE_PERIOD_DAYS;
    if (billable_days <= 0) return 0.0;
    
    double fine = billable_days * getDailyRate();
    if (fine > MAX_FINE) fine = MAX_FINE;
    return fine;
}

double FineCalculator::getTotalFines(const std::vector<Loan>& loans) const {
    double total = 0.0;
    for (size_t i = 0; i < loans.size(); ++i) {
        total += loans[i].getFineAmount();
    }
    return total;
}

double FineCalculator::applyDiscount(double fine, const Member& member) const {
    if (member.getType() == Member::MemberType::SENIOR) {
        return fine * 0.5;
    }
    return fine;
}

double FineCalculator::getMaxFine(const std::vector<Loan>& loans) const {
    if (loans.empty()) return 0.0;
    auto it = std::max_element(loans.begin(), loans.end(),
        [](const Loan& a, const Loan& b) {
            return a.getFineAmount() < b.getFineAmount();
        });
    return it->getFineAmount();
}

bool FineCalculator::hasPendingFines(const std::vector<Loan>& loans) const {
    double total = 0.0;
    for (const auto& loan : loans) {
        total += loan.getFineAmount();
    }
    return total > 0.0;
}
