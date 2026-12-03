#ifndef WORKFLOW_H
#define WORKFLOW_H
#include <fstream>
#include <ios>
#include <memory>
#include <vector>

#include "Worker.h"

namespace Workflow {
    extern std::vector<std::shared_ptr<Worker> > vec_workers;

    int banner();

    int createEmployees(const std::vector<std::shared_ptr<Worker> > &);

    void retrieveEmployees(bool print = true);

    bool saveWorkers(const std::string &fileName);

    int updateEmployees();

    int deleteEmployees();

    std::vector<std::shared_ptr<Worker> >::iterator findEmployee(const std::string &);

    void sortEmployees();

    bool clearFile(const std::string &);

    bool refreshFile(const std::string &);

    bool readFile(std::vector<std::shared_ptr<Worker> > &, const std::string &, std::ios::openmode mode = std::ios::in);

    template<typename T>
    bool writeFile(const T &t, const std::string &fileName,
                   std::ios::openmode mode = std::ios::out | std::ios::app,
                   bool ifEndline = true) {
        std::ofstream writer(fileName, mode);
        if (ifEndline) {
            writer << t << std::endl;
        } else {
            writer << t;
        }
        return writer.good();
    }
}


#endif //WORKFLOW_H
