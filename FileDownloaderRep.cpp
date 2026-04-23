#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <mutex>


std::mutex cout_mutex;

// Simulating downloading a file
void downloadFile(const std::string& url, int threadId) {
    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "[Thread " << threadId << "] Starting download: " << url << std::endl;
    }

    // Simulate downloading
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 + (threadId * 500)));

    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "[Thread " << threadId << "] Finished: " << url << std::endl;
    }
}

int main() {
    std::vector<std::string> urls = {
        "https://example.com/file1.zip",
        "https://example.com/file2.zip",
        "https://example.com/file3.zip",
        "https://example.com/file4.zip"
    };

    std::vector<std::thread> threads;

    // Launch threads
    for (int i = 0; i < urls.size(); ++i) {
        threads.emplace_back(downloadFile, urls[i], i + 1);
    }

    // Join threads
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    std::cout << "All files downloaded successfully." << std::endl;

    return 0;
}
