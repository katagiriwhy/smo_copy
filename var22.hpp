#ifndef VARIANT22_SIMULATOR_H_
#define VARIANT22_SIMULATOR_H_

#include <cstddef>
#include <vector>
#include <deque>
#include <random>
#include <optional>

#include "simulator_base.h"
#include "simulator_config.h"

class Variant22Simulator : public smo::SimulatorBase {
public:
    Variant22Simulator(std::vector<smo::Time> source_periods,
                       std::vector<double> device_coefficients,
                       std::size_t buffer_capacity,
                       std::size_t target_amount_of_requests);

    Variant22Simulator(smo::SimulatorConfig config);

    void Reset() override;

    // Методы для совместимости с интерфейсом печати
    std::vector<smo::Request> FakeBuffer() const;
    const std::vector<std::deque<smo::Request>>& RealBuffer() const;

protected:
    std::optional<smo::Request> PutInBuffer(smo::Request request) override;
    std::optional<smo::Request> TakeOutOfBuffer() override;
    std::optional<std::size_t> PickDevice() override;
    smo::Time DeviceProcessingTime(std::size_t device_id, const smo::Request& request) override;
    smo::Time SourcePeriod(std::size_t source_id) override;

private:
    void Init();

    std::vector<smo::Time> source_periods_;
    std::vector<double> device_coefficients_;
    std::size_t buffer_capacity_;

    // Буфер как вектор деков (зонная память)
    std::vector<std::deque<smo::Request>> buffer_;
    std::size_t buffer_size_ = 0;

    std::size_t device_pointer_ = 0;

    std::mt19937 random_gen_;
    std::exponential_distribution<> distribution_;
};

#endif