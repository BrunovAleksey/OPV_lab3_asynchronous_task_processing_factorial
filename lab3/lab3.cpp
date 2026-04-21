#include <iostream>
#include <future>
#include <thread>

unsigned long long add(long n) {
	unsigned long long res = 1;
		for (long i = 2; i <= n; i++) {
			res = res * i;
			//std::this_thread::sleep_for(std::chrono::seconds(1));
		}
	return res;
}

int main() {
	setlocale(LC_ALL, "");
	std::packaged_task<unsigned long long(unsigned long long)> task(add);
	std::future<unsigned long long> f = task.get_future();
	
	std::promise<void> completion_promise;
	std::future<void> completion_future = completion_promise.get_future();

	std::thread monitor([&completion_future] {
		std::cout << "Монитор: Ожидаю завершения вычислений..." << std::endl;
		completion_future.wait(); 
		std::cout << "Монитор: Вычисления завершены!" << std::endl;
		});

	std::thread worker([&task, &completion_promise] {
		auto t = std::move(task);
		t(20); 
		completion_promise.set_value();
		});
	
	std::cout << "Факториал: " << f.get() << std::endl;

	worker.join();
	monitor.join();
	return 0;
}




