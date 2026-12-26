#ifndef STUDENTS_LIST_HPP
#define STUDENTS_LIST_HPP

#include "../student/student.hpp"
#include <functional>
#include <vector>

class StudentsList {

public:
  StudentsList(std::vector<Student> students);

  enum class SortType { ByName, ByNameReverse, ByAvgGrade };
  enum class FilterType { None, RetakesOnly, WithoutRetakes };

  const std::vector<Student> &get_list() const;
  StudentsList::SortType get_sort_type() const;
  StudentsList::FilterType get_filter_type() const;

  void add_student(Student &student);
  void add_grade_by_id(int grade, int target_id);
  void remove_student_by_id(int target_id);
  void set_sort_type(StudentsList::SortType sort_type);
  void set_filter_type(StudentsList::FilterType filter_type);
  void update_filter_cache();

private:
  std::vector<Student> students_ = {};
  std::vector<Student> filtered_students_cache_ = {};
  StudentsList::SortType sort_type_ = StudentsList::SortType::ByName;
  StudentsList::FilterType filter_type_ = StudentsList::FilterType::None;

  bool execute_for_student(
      int id, std::function<void(std::vector<Student>::iterator)> callback);
  void sort_list();
  std::function<bool(const Student &a, const Student &b)>
  get_sort_comparator() const;
};

#endif