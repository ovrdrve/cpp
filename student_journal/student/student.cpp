#include "./student.hpp"
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <vector>

int Student::next_id = 1;

bool Student::is_valid_name(const std::string &name) {
  return !name.empty() && !(name.size() > 30);
}

bool Student::is_valid_grade(int grade) { return grade > 1 && grade < 6; }

Student::Student(std::string name, std::vector<int> grades)
    : name_(std::move(name)), grades_(std::move(grades)) {
  bool is_valid_grades =
      std::all_of(grades_.begin(), grades_.end(), is_valid_grade);

  if (is_valid_name(name_) && is_valid_grades) {
    id_ = next_id;
    next_id++;
  } else {
    throw std::runtime_error("Error: incorrect student data");
  }
}

float Student::get_average_grade() const {
  int sum = std::accumulate(grades_.begin(), grades_.end(), 0);
  return static_cast<float>(sum) / grades_.size();
}

int Student::get_bad_grades_count() const {
  int matches = std::count(grades_.begin(), grades_.end(), 2);
  return matches;
}

int Student::get_max_grade() const {
  if (grades_.size() == 0) {
    throw std::runtime_error("Students has no grades");
  }

  std::vector<int>::const_iterator it =
      std::max_element(grades_.begin(), grades_.end());
  return *it;
}

int Student::get_min_grade() const {
  if (grades_.size() == 0) {
    throw std::runtime_error("Students has no grades");
  }

  std::vector<int>::const_iterator it =
      std::min_element(grades_.begin(), grades_.end());
  return *it;
}

int Student::get_id() const { return id_; }

const std::string &Student::get_name() const { return name_; }

const std::vector<int> &Student::get_grades() const { return grades_; }

void Student::add_grade(int grade) {
  if (is_valid_grade(grade)) {
    grades_.push_back(grade);
  }
}