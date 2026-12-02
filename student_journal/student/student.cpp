#include "./student.hpp"
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <vector>

int Student::next_id = 1;

bool Student::is_valid_name(std::string name) {
  return !name.empty() && !(name.size() > 30);
}

bool Student::is_valid_grades(std::vector<int> grades) {
  bool is_valid_grades =
      std::all_of(grades.begin(), grades.end(),
                  [](int grade) { return grade > 1 && grade < 6; });

  return !grades.empty() && is_valid_grades;
}

Student::Student(std::string name, std::vector<int> grades)
    : name_(std::move(name)), grades_(std::move(grades)) {
  if (is_valid_name(name) && is_valid_grades(grades)) {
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

// void Student::set_grades(std::vector<int> new_grades) {
//   grades_ = std::move(new_grades);
// }