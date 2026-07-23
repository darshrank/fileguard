#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>

class FileGuard {
private:
    FILE* f;

    public:
    FileGuard(const char* filename, const char* mode) {
        try{
            f = fopen(filename, mode);
            if(!f) throw std::runtime_error("something went wrong in constructor");
        } catch (const std::exception& e){
            std::cout<< e.what() <<"\n";
            throw;
        }
    }

    FileGuard(const FileGuard& f) = delete;
    
    FileGuard& operator=(const FileGuard& f) = delete;
    
    FileGuard(FileGuard&& p) {
        f = p.get();
        p.f = nullptr;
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
    FileGuard f("test.txt", "w");
    fprintf(f.get(), "hello\n");
    fflush(f.get());
    throw std::runtime_error("oops");
}