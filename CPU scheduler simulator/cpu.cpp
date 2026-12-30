#include <iostream>
#include <sys/types.h>
#include <vector>
#include <cstdint>
#include <string>



    enum class TaskEnum 
    {
        waiting,
        ready,
        running,
        terminated
    };

    
    struct task 
    {
        int id;
        std::string name;
        uint32_t arrival_time;
        uint32_t remaining_time;
        uint32_t burst_time;
        int priority = 0;
        TaskEnum status = TaskEnum::waiting;

    };



    std::vector<task> tasks {
    {1, "Process A", 3, 5, 5, 1, TaskEnum::waiting}
    };






int main() 
{
    for (int i = 0; i < tasks.size(); ++i)
    {
        
        int status = static_cast<int>(tasks[i].status);
        std::cout << status << std::endl;
        
    }

}