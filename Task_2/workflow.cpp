#include "workflow.h"

#include <iostream>
#include <utility>
#include <limits>

#include "CONSTRAIN.h"
#include "file_io.h"
#include "sequence_util.h"


int banner() {
    std::string stars(43, '*');
    std::cout << stars << std::endl;
    std::cout << "***************欢迎参加演讲比赛***************" << std::endl;
    std::cout << "**************1. 开始演讲比赛 ***************" << std::endl;
    std::cout << "**************2. 查看往届记录 ***************" << std::endl;
    std::cout << "**************3. 清空比赛记录 ***************" << std::endl;
    std::cout << "**************0. 退出比赛程序 ***************" << std::endl;
    std::cout << stars << std::endl;
    std::cout << "请输入您的选择：";

    int choice = 0;
    while (!(std::cin >> choice) || (choice < 0 || choice > 3)) {
        std::cout << stars << std::endl;
        std::cout << "***************欢迎参加演讲比赛***************" << std::endl;
        std::cout << "**************1. 开始演讲比赛 ***************" << std::endl;
        std::cout << "**************2. 查看往届记录 ***************" << std::endl;
        std::cout << "**************3. 清空比赛记录 ***************" << std::endl;
        std::cout << "**************0. 退出比赛程序 ***************" << std::endl;
        std::cout << stars << std::endl;
        std::cout << "请输入您的选择：";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return choice;
}

std::array<std::vector<Candidate>, 2> initial() {
    std::vector<Candidate> candidates;
    for (int i = 0; i < CANDIDATE_NUMBER; i++) {
        std::string candidate_number = "1000";
        candidate_number += std::to_string(i);
        std::string candidate_statement = candidate_number;
        candidate_statement += "说了很多";
        Candidate candidate(candidate_number, candidate_statement);
        candidates.push_back(candidate);
    }
    shuffle_vector(candidates);
    return halve_vector(std::move(candidates));
}

std::vector<Candidate> group_match(std::vector<Candidate> group) {
    shuffle_vector(group);

    for (Candidate &member: group) {
        std::cout << member.presentation() << std::endl;
        std::cout << "评委打分：";
        double score;
        do {
            std::cin >> score;
            if (score < 0 || score > 100) {
                std::cout << "分数不对，请重新输入" << std::endl;
                std::cout << "评委打分：";
            }
        } while (score < 0 || score > 100);
        member.setScore(score);
    }

    std::sort(group.begin(), group.end(), [](const Candidate &a, const Candidate &b) {
        return a.getScore() > b.getScore();
    });

    return {std::make_move_iterator(group.begin()), std::make_move_iterator(group.begin() + 3)};
}

std::vector<Candidate> organize_final_members(const std::vector<std::vector<Candidate> > &group_match_result) {
    std::vector<Candidate> final_candidates;
    std::size_t reserve_size = 0;
    for (const auto &group: group_match_result) reserve_size += group.size();
    final_candidates.reserve(reserve_size);

    for (const auto &group: group_match_result) {
        final_candidates.insert(final_candidates.end(),
                                std::make_move_iterator(group.begin()),
                                std::make_move_iterator(group.end()));
    }
    return final_candidates;
}

std::vector<Candidate> final(std::vector<Candidate> final_candidates) {
    return group_match(std::move(final_candidates));
}

bool contest_result_output(const std::vector<Candidate> &result, const std::string &file_name) {
    try {
        if (!file_output(result, FILE_NAME)) {
            throw std::runtime_error("File output error");
        }
    } catch (std::exception &e) {
        std::cout << e.what() << std::endl;
        return false;
    }
    return true;
}

void presentation_contest() {
    std::array<std::vector<Candidate>, 2> groups = initial();
    std::vector<std::vector<Candidate> > group_match_result;
    std::for_each(groups.begin(), groups.end(), [&](std::vector<Candidate> group) {
        auto result = group_match(std::move(group));
        if (!contest_result_output(result, FILE_NAME)) {
            exit(1);
        }
        group_match_result.push_back(result);
    });

    std::vector<Candidate> final_candidates = organize_final_members(group_match_result);
    std::vector<Candidate> final_top3 = final(final_candidates);
    if (!file_output(final_top3, FILE_NAME)) {
        exit(1);
    }
}

void read_contest_result() {
    std::vector<Candidate> records;
    if (!file_input(records, FILE_NAME)) {
        std::cerr << "读取比赛记录失败\n";
    }
    std::cout << "选手姓名" << "\t" << "选手得分" << "\t" << "选手演讲词" << std::endl;
    for (const Candidate &record: records) {
        std::cout << record.toString("\t") << std::endl;
    }
}

void clear_contest_result() {
    std::string line;
    if (!file_output(line, FILE_NAME, std::ios::out | std::ios::trunc)) {
        exit(1);
    }
}
