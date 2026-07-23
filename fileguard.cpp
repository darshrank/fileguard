#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>

class FileGuard {
private:
    FILE* f;

    public:
    FileGuard(const char* filename, const char* mode) {
        f = fopen(filename, mode);
        if(!f) throw std::runtime_error("failed to open the file");
    }

    FileGuard(const FileGuard& f) = delete;
    
    FileGuard& operator=(const FileGuard& f) = delete;
    
    FileGuard(FileGuard&& p) {
        f = p.get();
        p.f = nullptr;
    }

    FileGuard& operator=(FileGuard&& p) noexcept {
        if(this != &p) {
            if(f) fclose(f);
            f = p.f;
            p.f = nullptr;
        }
        return *this;
    }
    
    FILE* get() {
        return f;
    }

    ~FileGuard() {
        if(f)
        fclose(f);
    }
};

int main() {
    try{
        FileGuard f1("a.txt", "w");
        FileGuard f2("b.txt", "w");
        f1 = std::move(f2);
        FileGuard f3(std::move(f1));
        fprintf(f3.get(), "hello\n");
        fflush(f3.get());
        throw std::runtime_error("oops");
    } catch (const std::exception& e) {
        std::cout<< "caught: "<<e.what() <<"\n";
    }
    
}