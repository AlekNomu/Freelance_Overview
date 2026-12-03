#ifndef DEFAULT_RATES_H
#define DEFAULT_RATES_H

#include <cstdint>

/**
 * @brief Rates of a freelancer in services, 2026 (same values as the app defaults)
 */
namespace DefaultRates
{
constexpr double URSSAF = 0.213;                /**< URSSAF contributions */
constexpr double INCOME_TAX = 0.195;            /**< Standard income tax */
constexpr double VERSEMENT_LIBERATOIRE = 0.022; /**< Income tax paid with the URSSAF contributions */
constexpr double COSTS = 50;                    /**< Monthly costs (€) */
constexpr uint32_t CAP_2026_SERVICES = 83600;   /**< Micro-entreprise revenue cap for services (€) */
}

#endif // DEFAULT_RATES_H
