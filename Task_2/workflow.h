#ifndef WORKFLOW_H
#define WORKFLOW_H
#include <array>
#include <vector>

#include "Candidate.h"

int banner();

std::array<std::vector<Candidate>, 2> initial();

std::vector<Candidate> group_match(std::vector<Candidate>);

std::vector<Candidate> final(std::vector<Candidate>);

std::vector<Candidate> organize_final_members(const std::vector<std::vector<Candidate> > &);

bool contest_result_output(const std::vector<Candidate> &result, const std::string &file_name);

void presentation_contest();

void read_contest_result();

void clear_contest_result();
#endif //WORKFLOW_H
