#include <iostream>
#include <string>
#include <map>

int main()
{
    int n = 5;
    std::string students[5] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    int marks[5] = {85, 92, 78, 90, 88};

    std::map<std::string, int> studentMarks;
    for (size_t i = 0; i < n; ++i) 
    {
        studentMarks[students[i]] = marks[i];
    }

    std::cout<<studentMarks["Alice"]<<std::endl;

    studentMarks["Alice"] = 95;
    
    std::cout<<studentMarks["Alice"]<<std::endl;

    std::cout<<studentMarks["Frank"]<<std::endl;

    studentMarks.erase("Frank");

    auto it = studentMarks.find("Frank");
    if (it != studentMarks.end())
    {
        std::cout << it->first << ": " << it->second << std::endl;
    } 
    else 
    {
        std::cout << "Frank not in the map" << std::endl;
    }

    for(const auto& pair : studentMarks) 
    {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }
    return 0;
}