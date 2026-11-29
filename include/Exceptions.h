#ifndef ERLHUB_EXCEPTIONS_H
#define ERLHUB_EXCEPTIONS_H

#include <exception>
#include <string>

/*
 * [UNIT IV: Custom Exception Hierarchy]
 *
 *   std::exception
 *        |
 *   ReliefException
 *        |-- CargoOverweightException
 *        |-- FuelDepletionException
 *        |-- DamagedCorridorException
 *        |-- InsufficientStockException
 *        |-- ValidationException
 *        |-- FileStorageException
 *
 * Because every class derives from ReliefException, one
 * "catch (const ReliefException& e)" block can handle all of them.
 */
namespace ReliefOps {

// [UNIT IV: Base Exception derived from std::exception]
class ReliefException : public std::exception {
public:
    explicit ReliefException(const std::string& message);

    // [UNIT IV: Overriding what()]
    const char* what() const noexcept override;

    // Name of the exception class, useful when caught by base reference.
    virtual const char* typeName() const noexcept;

private:
    std::string message_;
};

// [UNIT IV: Derived Exception] Load is heavier than the allowed limit.
class CargoOverweightException : public ReliefException {
public:
    CargoOverweightException(const std::string& subject, double weightKg, double limitKg);
    double getWeightKg() const;
    double getLimitKg() const;
    const char* typeName() const noexcept override;

private:
    double weightKg_;
    double limitKg_;
};

// [UNIT IV: Derived Exception] Not enough fuel for the distance.
class FuelDepletionException : public ReliefException {
public:
    FuelDepletionException(const std::string& vehicleName, double requiredFuel, double availableFuel);
    double getRequiredFuel() const;
    double getAvailableFuel() const;
    const char* typeName() const noexcept override;

private:
    double requiredFuel_;
    double availableFuel_;
};

// [UNIT IV: Derived Exception] The route is damaged, flooded or blocked.
class DamagedCorridorException : public ReliefException {
public:
    DamagedCorridorException(const std::string& routeName, int damagePercent, const std::string& reason);
    const std::string& getRouteName() const;
    int getDamagePercent() const;
    const char* typeName() const noexcept override;

private:
    std::string routeName_;
    int damagePercent_;
};

// [UNIT IV: Derived Exception] A depot does not have enough of an item.
class InsufficientStockException : public ReliefException {
public:
    InsufficientStockException(const std::string& depotName, const std::string& cargoName,
                               int requested, int available);
    int getRequested() const;
    int getAvailable() const;
    const char* typeName() const noexcept override;

private:
    int requested_;
    int available_;
};

// [UNIT IV: Derived Exception] A setter or function received a bad value.
class ValidationException : public ReliefException {
public:
    explicit ValidationException(const std::string& message);
    const char* typeName() const noexcept override;
};

// [UNIT IV: Derived Exception] A binary file could not be saved or loaded.
class FileStorageException : public ReliefException {
public:
    explicit FileStorageException(const std::string& message);
    const char* typeName() const noexcept override;
};

}  // namespace ReliefOps

#endif  // ERLHUB_EXCEPTIONS_H
