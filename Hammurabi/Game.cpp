#include "Game.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>

namespace hammurabi {

    namespace {

        std::mt19937 createSeededGenerator() {
            std::random_device rd;
            const auto now = static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
            std::seed_seq seed{ rd(), rd(), now, now ^ 0x9E3779B9u };
            return std::mt19937(seed);
        }

        long long seedCostForAcres(int acres) {
            // 0.5 бушеля на акр с округлением вверх для нечетного числа акров
            return (static_cast<long long>(acres) + 1) / 2;
        }

        bool readValidStateFromFile(const std::string& path, GameState& outState) {
            std::ifstream in(path);
            if (!in.is_open()) {
                return false;
            }
            in.imbue(std::locale::classic());

            std::string header;
            if (!(in >> header) || header != kSaveHeader) {
                return false;
            }

            GameState loaded;
            int plagueFlag = 0;

            if (!(in >> loaded.round
                >> loaded.population
                >> loaded.wheat
                >> loaded.acres
                >> loaded.landPrice
                >> loaded.starved
                >> loaded.immigrants
                >> plagueFlag
                >> loaded.harvestTotal
                >> loaded.wheatPerAcre
                >> loaded.ratsEaten
                >> loaded.yearsCompleted
                >> loaded.sumStarvationPercent)) {
                return false;
            }

            // Проверка корректности загруженных значений
            if (loaded.round < 1 || loaded.round > kTotalRounds) {
                return false;
            }

            if (loaded.population <= 0) {
                return false;
            }

            if (loaded.wheat < 0 || loaded.acres < 0) {
                return false;
            }

            if (loaded.landPrice < kMinLandPrice || loaded.landPrice > kMaxLandPrice) {
                return false;
            }

            if (loaded.starved < 0 || loaded.immigrants < 0) {
                return false;
            }

            if (plagueFlag != 0 && plagueFlag != 1) {
                return false;
            }

            if (loaded.harvestTotal < 0 || loaded.wheatPerAcre < 0 || loaded.ratsEaten < 0) {
                return false;
            }

            if (loaded.round > 1 &&
                (loaded.wheatPerAcre < kMinHarvestPerAcre || loaded.wheatPerAcre > kMaxHarvestPerAcre)) {
                return false;
            }

            if (loaded.yearsCompleted != loaded.round - 1) {
                return false;
            }

            if (!std::isfinite(loaded.sumStarvationPercent) ||
                loaded.sumStarvationPercent < 0.0 ||
                loaded.sumStarvationPercent > 100.0 * static_cast<double>(loaded.yearsCompleted)) {
                return false;
            }

            loaded.plague = (plagueFlag == 1);
            outState = loaded;
            return true;
        }

    } // namespace

    HammurabiGame::HammurabiGame(std::string saveFilePath)
        : saveFilePath_(std::move(saveFilePath)),
        rng_(createSeededGenerator()) {
    }

    int HammurabiGame::randomInt(int minVal, int maxVal) {
        std::uniform_int_distribution<int> dist(minVal, maxVal);
        return dist(rng_);
    }

    void HammurabiGame::rollLandPrice() {
        state_.landPrice = randomInt(kMinLandPrice, kMaxLandPrice);
    }

    void HammurabiGame::startNewGame() {
        state_ = GameState{};
        rollLandPrice();
    }

    bool HammurabiGame::hasValidSave() const {
        GameState dummy;
        return readValidStateFromFile(saveFilePath_, dummy);
    }

    bool HammurabiGame::saveGame() const {
        std::ofstream out(saveFilePath_, std::ios::trunc);
        if (!out.is_open()) {
            return false;
        }
        out.imbue(std::locale::classic());

        out << kSaveHeader << '\n'
            << state_.round << '\n'
            << state_.population << '\n'
            << state_.wheat << '\n'
            << state_.acres << '\n'
            << state_.landPrice << '\n'
            << state_.starved << '\n'
            << state_.immigrants << '\n'
            << (state_.plague ? 1 : 0) << '\n'
            << state_.harvestTotal << '\n'
            << state_.wheatPerAcre << '\n'
            << state_.ratsEaten << '\n'
            << state_.yearsCompleted << '\n'
            << std::setprecision(17) << state_.sumStarvationPercent << '\n';

        return out.good();
    }

    bool HammurabiGame::loadGame() {
        return readValidStateFromFile(saveFilePath_, state_);
    }

    bool HammurabiGame::deleteSaveFile() const {
        return std::remove(saveFilePath_.c_str()) == 0;
    }

    const char* HammurabiGame::pluralize(int n, const PluralForms& forms) {
        const int absVal = (n < 0) ? -n : n;
        const int mod100 = absVal % 100;

        if (mod100 >= 11 && mod100 <= 14) {
            return forms.many;
        }

        const int mod10 = absVal % 10;
        if (mod10 == 1) {
            return forms.one;
        }
        if (mod10 >= 2 && mod10 <= 4) {
            return forms.few;
        }
        return forms.many;
    }

    bool HammurabiGame::readInt(const std::string& prompt, int& outValue) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line)) {
                return false;
            }

            const std::size_t start = line.find_first_not_of(" \t\r\n");
            if (start == std::string::npos) {
                std::cout << text.ERR_EMPTY_INT;
                continue;
            }
            const std::size_t end = line.find_last_not_of(" \t\r\n");
            const std::string trimmed = line.substr(start, end - start + 1);

            std::istringstream iss(trimmed);
            iss.imbue(std::locale::classic());
            long long val = 0;
            char extra = '\0';
            if (!(iss >> val) || (iss >> extra) ||
                val < std::numeric_limits<int>::min() ||
                val > std::numeric_limits<int>::max()) {
                std::cout << text.ERR_INVALID_INT;
                continue;
            }

            outValue = static_cast<int>(val);
            return true;
        }
    }

    void HammurabiGame::printIntro() const {
        std::cout << text.BANNER_LINE
            << text.INTRO_TITLE
            << text.BANNER_LINE
            << text.INTRO_YEARS_PREFIX << kTotalRounds << text.INTRO_YEARS_SUFFIX
            << text.INTRO_DESCRIPTION;
    }

    void HammurabiGame::printRoundReport(bool isFinalReport) const {
        std::cout << text.REPORT_HEADER
            << (isFinalReport ? text.REPORT_FINAL_YEAR_PREFIX : text.REPORT_YEAR_PREFIX)
            << state_.round << text.REPORT_YEAR_SUFFIX;

        const bool hasPreviousYear = isFinalReport || (state_.round > 1);
        if (hasPreviousYear) {
            if (state_.starved > 0 && state_.immigrants > 0) {
                std::cout << state_.starved << ' '
                    << pluralize(state_.starved, text.VERB_STARVED)
                    << text.REPORT_STARVED_SUFFIX
                    << text.REPORT_AND
                    << state_.immigrants << ' '
                    << pluralize(state_.immigrants, text.VERB_ARRIVED)
                    << text.REPORT_ARRIVED_SUFFIX;
            }
            else if (state_.starved > 0) {
                std::cout << state_.starved << ' '
                    << pluralize(state_.starved, text.VERB_STARVED)
                    << text.REPORT_STARVED_SUFFIX
                    << text.REPORT_LINE_END;
            }
            else if (state_.immigrants > 0) {
                std::cout << state_.immigrants << ' '
                    << pluralize(state_.immigrants, text.VERB_ARRIVED)
                    << text.REPORT_ARRIVED_SUFFIX;
            }

            if (state_.plague) {
                std::cout << text.REPORT_PLAGUE;
            }
        }

        std::cout << text.REPORT_POPULATION_PREFIX << state_.population << ' '
            << pluralize(state_.population, text.NOUN_PERSON) << text.REPORT_LINE_END;

        if (hasPreviousYear) {
            std::cout << text.REPORT_HARVEST_PREFIX << state_.harvestTotal << ' '
                << pluralize(state_.harvestTotal, text.NOUN_BUSHEL)
                << text.REPORT_HARVEST_MID << state_.wheatPerAcre << ' '
                << pluralize(state_.wheatPerAcre, text.NOUN_BUSHEL)
                << text.REPORT_HARVEST_SUFFIX;
            std::cout << text.REPORT_RATS_PREFIX << state_.ratsEaten << ' '
                << pluralize(state_.ratsEaten, text.NOUN_BUSHEL)
                << text.REPORT_RATS_MID << state_.wheat << ' '
                << pluralize(state_.wheat, text.NOUN_BUSHEL)
                << text.REPORT_RATS_SUFFIX;
        }
        else {
            std::cout << text.REPORT_START_WHEAT_PREFIX << state_.wheat << ' '
                << pluralize(state_.wheat, text.NOUN_BUSHEL)
                << text.REPORT_START_WHEAT_SUFFIX;
        }

        std::cout << text.REPORT_ACRES_PREFIX << state_.acres << ' '
            << pluralize(state_.acres, text.NOUN_ACRE) << text.REPORT_LINE_END;

        if (!isFinalReport) {
            std::cout << text.REPORT_PRICE_PREFIX << state_.landPrice << ' '
                << pluralize(state_.landPrice, text.NOUN_BUSHEL)
                << text.REPORT_PRICE_SUFFIX;
        }
    }

    bool HammurabiGame::validateOrders(const RoundOrders& orders, std::string& errorMessage) const {
        if (orders.buyAcres < 0 || orders.sellAcres < 0 ||
            orders.feedBushels < 0 || orders.plantAcres < 0) {
            errorMessage = text.ERR_NEGATIVE;
            return false;
        }

        if (orders.buyAcres > 0 && orders.sellAcres > 0) {
            errorMessage = text.ERR_BUY_AND_SELL;
            return false;
        }

        if (orders.sellAcres > state_.acres) {
            errorMessage = text.ERR_NOT_ENOUGH_LAND_SELL;
            return false;
        }

        const long long buyCost = static_cast<long long>(orders.buyAcres) * state_.landPrice;
        if (buyCost > state_.wheat) {
            errorMessage = text.ERR_NOT_ENOUGH_WHEAT_BUY;
            return false;
        }

        const long long sellIncome = static_cast<long long>(orders.sellAcres) * state_.landPrice;
        const long long wheatAfterTrade = static_cast<long long>(state_.wheat) - buyCost + sellIncome;
        const long long acresAfterTrade = static_cast<long long>(state_.acres) + orders.buyAcres - orders.sellAcres;

        if (acresAfterTrade > std::numeric_limits<int>::max() || wheatAfterTrade > std::numeric_limits<int>::max()) {
            errorMessage = text.ERR_TREASURY_OVERFLOW;
            return false;
        }

        if (orders.plantAcres > acresAfterTrade) {
            errorMessage = text.ERR_NOT_ENOUGH_LAND_PLANT;
            return false;
        }

        const long long maxWorkableAcres =
            static_cast<long long>(state_.population) * kMaxAcresPerPerson;
        if (orders.plantAcres > maxWorkableAcres) {
            errorMessage = text.ERR_NOT_ENOUGH_WORKERS;
            return false;
        }

        const long long seedCost = seedCostForAcres(orders.plantAcres);
        const long long totalWheatNeeded = static_cast<long long>(orders.feedBushels) + seedCost;
        if (totalWheatNeeded > wheatAfterTrade) {
            errorMessage = text.ERR_NOT_ENOUGH_WHEAT_TOTAL;
            return false;
        }

        errorMessage.clear();
        return true;
    }

    TurnResult HammurabiGame::applyOrdersAndAdvance(const RoundOrders& orders) {
        // 1. Применение приказов игрока
        const long long buyCost = static_cast<long long>(orders.buyAcres) * state_.landPrice;
        const long long sellIncome = static_cast<long long>(orders.sellAcres) * state_.landPrice;
        const long long seedCost = seedCostForAcres(orders.plantAcres);

        state_.acres = static_cast<int>(static_cast<long long>(state_.acres) + orders.buyAcres - orders.sellAcres);
        long long wheatNow = static_cast<long long>(state_.wheat) - buyCost + sellIncome - orders.feedBushels - seedCost;

        // 2. Сбор урожая
        state_.wheatPerAcre = randomInt(kMinHarvestPerAcre, kMaxHarvestPerAcre);
        const long long harvest = static_cast<long long>(orders.plantAcres) * state_.wheatPerAcre;
        state_.harvestTotal = (harvest > std::numeric_limits<int>::max())
            ? std::numeric_limits<int>::max()
            : static_cast<int>(harvest);

        wheatNow += state_.harvestTotal;
        if (wheatNow > std::numeric_limits<int>::max()) {
            wheatNow = std::numeric_limits<int>::max();
        }
        state_.wheat = static_cast<int>(wheatNow);

        // 3. Потери от крыс (от 0 до 7% имеющегося зерна с учетом урожая)
        const int maxRats = static_cast<int>(kMaxRatFraction * static_cast<double>(state_.wheat));
        state_.ratsEaten = (maxRats > 0) ? randomInt(0, maxRats) : 0;
        state_.wheat -= state_.ratsEaten;

        // 4. Голод
        const int popBeforeStarvation = state_.population;
        const int peopleFed = orders.feedBushels / kBushelsPerPerson;
        state_.starved = (peopleFed >= popBeforeStarvation) ? 0 : (popBeforeStarvation - peopleFed);

        const double starvationPercent = (100.0 * static_cast<double>(state_.starved)) / static_cast<double>(popBeforeStarvation);
        state_.sumStarvationPercent += starvationPercent;
        ++state_.yearsCompleted;

        state_.population -= state_.starved;
        state_.immigrants = 0;
        state_.plague = false;

        if (state_.population <= 0) {
            return TurnResult::DefeatExtinction;
        }

        // Строгая проверка > 45% без погрешностей чисел с плавающей точкой
        if (static_cast<long long>(state_.starved) * 100 >
            static_cast<long long>(popBeforeStarvation) * kMaxStarvationPercent) {
            return TurnResult::DefeatStarvation;
        }

        // 5. Прибытие новых жителей
        long long newArrivals =
            static_cast<long long>(state_.starved) / 2 +
            (static_cast<long long>(5 - state_.wheatPerAcre) * state_.wheat) / 600 + 1;
        if (newArrivals < 0) newArrivals = 0;
        if (newArrivals > kMaxImmigrants) newArrivals = kMaxImmigrants;
        state_.immigrants = static_cast<int>(newArrivals);
        state_.population += state_.immigrants;

        // 6. Чума (вероятность 15%, уменьшает население наполовину с округлением вниз)
        state_.plague = (randomInt(1, 100) <= kPlagueChancePercent);
        if (state_.plague) {
            state_.population /= 2;
            if (state_.population <= 0) {
                return TurnResult::DefeatExtinction;
            }
        }

        // 7. Проверка окончания 10 раундов или переход к следующему году
        if (state_.round >= kTotalRounds) {
            return TurnResult::Victory;
        }

        ++state_.round;
        rollLandPrice();
        return TurnResult::Continue;
    }

    bool HammurabiGame::askResumeOrNew() {
        GameState saved;
        if (!readValidStateFromFile(saveFilePath_, saved)) {
            startNewGame();
            return true;
        }

        std::cout << text.SAVE_FOUND_PREFIX << saved.round
            << text.SAVE_FOUND_POP << saved.population
            << text.SAVE_FOUND_WHEAT << saved.wheat
            << text.SAVE_FOUND_ACRES << saved.acres
            << text.SAVE_FOUND_SUFFIX;

        while (true) {
            int choice = 0;
            if (!readInt(text.PROMPT_RESUME, choice)) {
                return false;
            }
            if (choice == 1) {
                state_ = saved;
                std::cout << text.SAVE_LOADED;
                return true;
            }
            if (choice == 2) {
                deleteSaveFile();
                startNewGame();
                std::cout << text.NEW_GAME_STARTED;
                return true;
            }
            std::cout << text.ERR_CHOICE_1_OR_2;
        }
    }

    bool HammurabiGame::askRoundAction(bool& wantToExit) {
        wantToExit = false;
        while (true) {
            std::cout << text.MENU_CONTINUE
                << text.MENU_SAVE_EXIT;
            int choice = 0;
            if (!readInt(text.PROMPT_ACTION, choice)) {
                wantToExit = true;
                return false;
            }
            if (choice == 1) {
                return true;
            }
            if (choice == 0) {
                wantToExit = true;
                return true;
            }
            std::cout << text.ERR_CHOICE_1_OR_0;
        }
    }

    bool HammurabiGame::promptOrders(RoundOrders& orders) {
        while (true) {
            std::cout << text.PROMPT_ORDERS_HEADER;
            RoundOrders candidate;

            if (!readInt(text.PROMPT_BUY_ACRES, candidate.buyAcres)) {
                return false;
            }

            if (candidate.buyAcres == 0) {
                if (!readInt(text.PROMPT_SELL_ACRES, candidate.sellAcres)) {
                    return false;
                }
            }
            else {
                candidate.sellAcres = 0;
            }

            if (!readInt(text.PROMPT_FEED_BUSHELS, candidate.feedBushels)) {
                return false;
            }
            if (!readInt(text.PROMPT_PLANT_ACRES, candidate.plantAcres)) {
                return false;
            }

            std::string errorMessage;
            if (validateOrders(candidate, errorMessage)) {
                orders = candidate;
                return true;
            }

            std::cout << text.WARN_MERCY_PREFIX
                << state_.population << ' '
                << pluralize(state_.population, text.NOUN_PERSON) << text.WARN_MERCY_COMMA
                << state_.wheat << ' '
                << pluralize(state_.wheat, text.NOUN_BUSHEL) << text.WARN_MERCY_WHEAT_AND
                << state_.acres << ' '
                << pluralize(state_.acres, text.NOUN_ACRE) << text.WARN_MERCY_ACRES_SUFFIX
                << errorMessage << '\n';
        }
    }

    void HammurabiGame::printFinalEvaluation(TurnResult result) const {
        std::cout << '\n' << text.BANNER_LINE;
        if (result == TurnResult::DefeatExtinction) {
            std::cout << text.END_EXTINCTION
                << text.BANNER_LINE;
            return;
        }

        if (result == TurnResult::DefeatStarvation) {
            std::cout << text.END_STARVATION_PREFIX << kMaxStarvationPercent
                << text.END_STARVATION_SUFFIX
                << text.BANNER_LINE;
            return;
        }

        const double avgStarvationPercent =
            (state_.yearsCompleted > 0)
            ? (state_.sumStarvationPercent / static_cast<double>(state_.yearsCompleted))
            : 0.0;
        const double acresPerPerson =
            (state_.population > 0)
            ? (static_cast<double>(state_.acres) / static_cast<double>(state_.population))
            : 0.0;

        std::cout << std::fixed << std::setprecision(2);
        std::cout << text.STATS_HEADER_PREFIX << kTotalRounds << text.STATS_HEADER_SUFFIX
            << text.STATS_STARVATION << avgStarvationPercent << "%\n"
            << text.STATS_ACRES_PER_PERSON << acresPerPerson << "\n\n";

        if (avgStarvationPercent > 33.0 && acresPerPerson < 7.0) {
            std::cout << text.GRADE_BAD;
        }
        else if (avgStarvationPercent > 10.0 && acresPerPerson < 9.0) {
            std::cout << text.GRADE_SATISFACTORY;
        }
        else if (avgStarvationPercent > 3.0 && acresPerPerson < 10.0) {
            std::cout << text.GRADE_GOOD;
        }
        else {
            std::cout << text.GRADE_EXCELLENT;
        }
        std::cout << text.BANNER_LINE;
    }

    void HammurabiGame::run() {
        printIntro();
        if (!askResumeOrNew()) {
            std::cout << text.EOF_GOODBYE;
            return;
        }

        while (true) {
            printRoundReport(false);

            bool wantToExit = false;
            askRoundAction(wantToExit);
            if (wantToExit) {
                if (saveGame()) {
                    std::cout << text.SAVE_EXIT_OK_PREFIX << saveFilePath_ << text.SAVE_EXIT_OK_SUFFIX;
                }
                else {
                    std::cout << text.SAVE_EXIT_FAIL_PREFIX << saveFilePath_ << text.SAVE_EXIT_FAIL_SUFFIX;
                }
                return;
            }

            RoundOrders orders;
            if (!promptOrders(orders)) {
                if (saveGame()) {
                    std::cout << text.INPUT_INTERRUPTED_PREFIX << saveFilePath_ << text.INPUT_INTERRUPTED_SUFFIX;
                }
                return;
            }

            const TurnResult result = applyOrdersAndAdvance(orders);
            if (result == TurnResult::Continue) {
                saveGame();
                continue;
            }

            printRoundReport(true);
            printFinalEvaluation(result);
            deleteSaveFile();
            return;
        }
    }

} // namespace hammurabi
