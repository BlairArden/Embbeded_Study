#include "Candidate.h"

#include <iomanip>
#include <sstream>
#include <utility>
#include <vector>

Candidate::Candidate() = default;

Candidate::Candidate(std::string candidateNo) : candidateNo(std::move(candidateNo)) {
}

Candidate::Candidate(std::string candidateNo, std::string statement)
    : candidateNo(std::move(candidateNo)), statement(std::move(statement)) {
}

Candidate::Candidate(std::string candidateNo, double score, std::string statement)
    : candidateNo(std::move(candidateNo)), score(score), statement(std::move(statement)) {
}

std::string Candidate::presentation() const {
    std::ostringstream os;
    os << "候选人编号：" << candidateNo << "  " << "正在演讲：" << statement << std::endl;
    return os.str();
}

void Candidate::setScore(double score) {
    this->score = score;
}

double Candidate::getScore() const {
    return score;
}

std::string Candidate::toString(const std::string &delimiter) const {
    std::ostringstream os;
    os << "选手编号：" << candidateNo << delimiter
            << "选手得分：" << std::fixed << std::setprecision(2) << std::setw(6) << score << delimiter
            << "选手演讲词" << statement;
    return os.str();
}

std::ostream &operator<<(std::ostream &os, const Candidate &candidate) {
    os << candidate.candidateNo << "," << candidate.score << "," << candidate.statement;
    return os;
}

std::istream &operator>>(std::istream &is, Candidate &candidate) {
    std::string line;
    if (!std::getline(is, line)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    std::istringstream input(line);
    std::vector<std::string> parameters;
    std::string interim;
    while (std::getline(input, interim, ',')) {
        parameters.push_back(interim);
    }

    candidate = Candidate(parameters[0], std::stod(parameters[1]), parameters[2]);
    return is;
}
