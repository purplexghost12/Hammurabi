#pragma once

#include <random>
#include <string>

#include "GameText.h"

namespace hammurabi {

    constexpr int kTotalRounds = 10;
    constexpr int kInitialPopulation = 100;
    constexpr int kInitialWheat = 2800;
    constexpr int kInitialAcres = 1000;

    constexpr int kMinLandPrice = 17;
    constexpr int kMaxLandPrice = 26;
    constexpr int kMinHarvestPerAcre = 1;
    constexpr int kMaxHarvestPerAcre = 6;
    constexpr double kMaxRatFraction = 0.07;
    constexpr int kPlagueChancePercent = 15;

    constexpr int kBushelsPerPerson = 20;
    constexpr int kMaxAcresPerPerson = 10;
    constexpr int kMaxStarvationPercent = 45;
    constexpr int kMaxImmigrants = 50;

    // Технические константы формата файла сохранения (не игровой текст)
    constexpr const char* kDefaultSaveFile = "hammurabi_save.txt";
    constexpr const char* kSaveHeader = "HAMMURABI_V1";

    struct GameState {
        int round = 1;
        int population = kInitialPopulation;
        int wheat = kInitialWheat;
        int acres = kInitialAcres;
        int landPrice = 0;

        // Отчет за прошлый год (актуален при round > 1 или в конце игры)
        int starved = 0;
        int immigrants = 0;
        bool plague = false;
        int harvestTotal = 0;
        int wheatPerAcre = 0;
        int ratsEaten = 0;

        // Накопленная статистика для итоговой оценки
        int yearsCompleted = 0;
        double sumStarvationPercent = 0.0;
    };

    struct RoundOrders {
        int buyAcres = 0;
        int sellAcres = 0;
        int feedBushels = 0;
        int plantAcres = 0;
    };

    enum class TurnResult {
        Continue,
        Victory,
        DefeatStarvation,
        DefeatExtinction
    };

    class HammurabiGame {
    public:
        explicit HammurabiGame(std::string saveFilePath = kDefaultSaveFile);

        void run();

        // Вспомогательные методы (можно использовать и для модульного тестирования)
        void startNewGame();
        bool saveGame() const;
        bool loadGame();
        bool deleteSaveFile() const;
        bool hasValidSave() const;

        bool validateOrders(const RoundOrders& orders, std::string& errorMessage) const;
        TurnResult applyOrdersAndAdvance(const RoundOrders& orders);

        const GameState& state() const { return state_; }

    private:
        GameState state_;
        std::string saveFilePath_;
        std::mt19937 rng_;

        int randomInt(int minVal, int maxVal);
        void rollLandPrice();

        void printIntro() const;
        void printRoundReport(bool isFinalReport) const;
        bool askResumeOrNew();
        bool askRoundAction(bool& wantToExit);
        bool promptOrders(RoundOrders& orders);
        void printFinalEvaluation(TurnResult result) const;

        static bool readInt(const std::string& prompt, int& outValue);
        static const char* pluralize(int n, const PluralForms& forms);
    };

} // namespace hammurabi
