#ifndef CANDIDATE_H
#define CANDIDATE_H
#include <string>

class Candidate {
    std::string candidateNo;
    double score{};
    std::string statement;

public:
    Candidate();

    explicit Candidate(std::string candidateNo);

    Candidate(std::string candidateNo, std::string statement);

    Candidate(std::string, double, std::string);

    std::string presentation() const;

    void setScore(double score);

    double getScore() const;

    std::string toString(const std::string& delimiter = " ") const;

    friend std::ostream &operator<<(std::ostream &, const Candidate &);

    friend std::istream &operator>>(std::istream &, Candidate &);
};

#endif //CANDIDATE_H
