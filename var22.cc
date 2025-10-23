#include "var22.hpp"
#include <algorithm>
#include <vector>

Variant22Simulator::Variant22Simulator(std::vector<smo::Time> source_periods,
                                       std::vector<double> device_coefficients,
                                       std::size_t buffer_capacity,
                                       std::size_t target_amount_of_requests)
        : smo::SimulatorBase(source_periods.size(), device_coefficients.size(), target_amount_of_requests),
          source_periods_(std::move(source_periods)),
          device_coefficients_(std::move(device_coefficients)),
          buffer_capacity_(buffer_capacity) {

    buffer_.resize(source_periods_.size());
    random_gen_ = std::mt19937(std::random_device{}());
    distribution_ = std::exponential_distribution<>(1.0);

    Init();
}

Variant22Simulator::Variant22Simulator(smo::SimulatorConfig config)
        : Variant22Simulator(std::move(config.source_periods),
                             std::move(config.device_coefficients),
                             config.buffer_capacity,
                             config.target_amount_of_requests) {
}

void Variant22Simulator::Reset() {
    smo::SimulatorBase::Reset();

    for (auto& subbuffer : buffer_) {
        subbuffer.clear();
    }
    buffer_size_ = 0;
    device_pointer_ = 0;

    Init();
}

void Variant22Simulator::Init() {
    for (std::size_t i = 0; i < source_periods_.size(); ++i) {
        AddSpecialEvent(smo::SpecialEvent{
                smo::SpecialEventKind::generateNewRequest,
                source_periods_[i],
                i
        });
    }
}

std::optional<smo::Request> Variant22Simulator::PutInBuffer(smo::Request request) {
    // Проверка валидности source_id
    if (request.source_id >= buffer_.size()) {
        return request; // Отказ, если source_id невалиден
    }

    auto& subbuffer = buffer_[request.source_id];

    if (buffer_size_ < buffer_capacity_) {
        // Есть свободное место - добавляем заявку в конец
        subbuffer.push_back(request);
        buffer_size_++;
        return std::nullopt;
    } else {
        // Буфер полный - применяем Д10О4 (последняя поступившая в буфер)
        std::optional<smo::Request> rejected_request;
        std::size_t rejected_source_id = 0;

        // Ищем самую новую заявку во всем буфере
        for (std::size_t i = 0; i < buffer_.size(); ++i) {
            if (!buffer_[i].empty()) {
                const auto& candidate = buffer_[i].back(); // Самая новая заявка в зоне
                if (!rejected_request.has_value() ||
                    candidate.generation_time > rejected_request->generation_time) {
                    rejected_request = candidate;
                    rejected_source_id = i;
                }
            }
        }

        if (rejected_request.has_value()) {
            // Удаляем самую новую заявку из буфера
            buffer_[rejected_source_id].pop_back();
            buffer_size_--;

            // Добавляем новую заявку
            buffer_[request.source_id].push_back(request);
            buffer_size_++;

            return rejected_request;
        } else {
            // Если почему-то не нашли заявку для удаления (это не должно происходить)
            return request;
        }
    }
}

std::optional<smo::Request> Variant22Simulator::TakeOutOfBuffer() {
    if (buffer_size_ == 0) {
        return std::nullopt;
    }

    // Д2Б4 - приоритет по номеру источника, среди одинаковых - последняя поступившая
    std::optional<smo::Request> best_request;
    std::size_t best_source_id = buffer_.size(); // Инициализируем невалидным значением

    // Ищем источник с наименьшим номером, у которого есть заявки
    for (std::size_t i = 0; i < buffer_.size(); ++i) {
        if (!buffer_[i].empty()) {
            // Для Д2Б4: среди заявок одного источника выбираем последнюю поступившую
            // (последнюю в деке - самую новую)
            if (!best_request.has_value() || i < best_source_id) {
                best_request = buffer_[i].back();
                best_source_id = i;
            }
        }
    }

    if (best_request.has_value() && best_source_id < buffer_.size()) {
        // Удаляем выбранную заявку из буфера (последнюю в деке)
        buffer_[best_source_id].pop_back();
        buffer_size_--;
        return best_request;
    }

    return std::nullopt;
}

std::optional<std::size_t> Variant22Simulator::PickDevice() {
    // Д2П2 - выбор прибора по кольцу

    const auto& devices = device_statistics();

    // Начинаем поиск с текущего указателя
    for (std::size_t i = 0; i < devices.size(); ++i) {
        std::size_t device_index = (device_pointer_ + i) % devices.size();
        if (!devices[device_index].current_request.has_value()) {
            device_pointer_ = (device_index + 1) % devices.size();
            return device_index;
        }
    }

    return std::nullopt;
}

smo::Time Variant22Simulator::DeviceProcessingTime(std::size_t device_id, const smo::Request& request) {
    // ПЗ1 - экспоненциальное распределение времени обслуживания
    return static_cast<smo::Time>(device_coefficients_[device_id] * distribution_(random_gen_));
}

smo::Time Variant22Simulator::SourcePeriod(std::size_t source_id) {
    // ИЗ2 - равномерное распределение
    return source_periods_[source_id];
}

std::vector<smo::Request> Variant22Simulator::FakeBuffer() const {
    std::vector<smo::Request> result;

    // Собираем все заявки из всех зон буфера
    for (const auto& subbuffer : buffer_) {
        result.insert(result.end(), subbuffer.begin(), subbuffer.end());
    }

    // Сортируем в порядке, соответствующем дисциплине Д2Б4:
    // 1. По приоритету источника (меньший номер - высший приоритет)
    // 2. Среди одного источника - последняя поступившая первая
    std::sort(result.begin(), result.end(),
              [](const smo::Request& lhs, const smo::Request& rhs) {
                  if (lhs.source_id != rhs.source_id) {
                      return lhs.source_id < rhs.source_id;
                  }
                  // Для одинаковых источников - более поздняя заявка первой
                  return lhs.generation_time > rhs.generation_time;
              });

    return result;
}

const std::vector<std::deque<smo::Request>>& Variant22Simulator::RealBuffer() const {
    return buffer_;
}