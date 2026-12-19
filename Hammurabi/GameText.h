#pragma once

// Тут собран весь текст для удобства в едином месте, обращение - text.INTRO_TITLE

namespace hammurabi {

    // Три формы слова склонения: 1, 2–4, 5+ (например - акр, акра, акров)
    struct PluralForms {
        const char* one;
        const char* few;
        const char* many;
    };

    struct GameText {
        // Заставка и общие элементы 
        const char* BANNER_LINE =
            "====================================================\n";
        const char* INTRO_TITLE =
            "             ХАММУРАПИ — ПРАВИТЕЛЬ ВАВИЛОНА         \n";
        const char* INTRO_YEARS_PREFIX =
            "Вам предстоит править древним Вавилоном ";
        const char* INTRO_YEARS_SUFFIX =
            " лет.\n";
        const char* INTRO_DESCRIPTION =
            "Распоряжайтесь землей, пшеницей и судьбой народа с умом.\n\n";

        // Формы склонения 
        PluralForms NOUN_PERSON = { "человек", "человека", "человек" };
        PluralForms NOUN_BUSHEL = { "бушель", "бушеля", "бушелей" };
        PluralForms NOUN_ACRE = { "акр", "акра", "акров" };
        PluralForms VERB_STARVED = { "человек умер", "человека умерли", "человек умерли" };
        PluralForms VERB_ARRIVED = { "человек прибыл", "человека прибыли", "человек прибыли" };

        // Отчет советника 
        const char* REPORT_HEADER =
            "\nМой повелитель, соизволь поведать тебе\n";
        const char* REPORT_YEAR_PREFIX =
            "в году ";
        const char* REPORT_FINAL_YEAR_PREFIX =
            "по итогам года ";
        const char* REPORT_YEAR_SUFFIX =
            " твоего высочайшего правления\n";
        const char* REPORT_STARVED_SUFFIX =
            " с голоду";
        const char* REPORT_AND =
            ", и ";
        const char* REPORT_ARRIVED_SUFFIX =
            " в наш великий город;\n";
        const char* REPORT_LINE_END =
            ";\n";
        const char* REPORT_PLAGUE =
            "Чума уничтожила половину населения;\n";
        const char* REPORT_POPULATION_PREFIX =
            "Население города сейчас составляет ";
        const char* REPORT_HARVEST_PREFIX =
            "Мы собрали ";
        const char* REPORT_HARVEST_MID =
            " пшеницы, по ";
        const char* REPORT_HARVEST_SUFFIX =
            " с акра;\n";
        const char* REPORT_RATS_PREFIX =
            "Крысы истребили ";
        const char* REPORT_RATS_MID =
            " пшеницы, оставив ";
        const char* REPORT_RATS_SUFFIX =
            " в амбарах;\n";
        const char* REPORT_START_WHEAT_PREFIX =
            "В закромах города сейчас ";
        const char* REPORT_START_WHEAT_SUFFIX =
            " пшеницы;\n";
        const char* REPORT_ACRES_PREFIX =
            "Город сейчас занимает ";
        const char* REPORT_PRICE_PREFIX =
            "1 акр земли стоит сейчас ";
        const char* REPORT_PRICE_SUFFIX =
            ".\n";

        // Загрузка сохранения и главное меню 
        const char* SAVE_FOUND_PREFIX =
            "Обнаружено сохранение (год ";
        const char* SAVE_FOUND_POP =
            ", население: ";
        const char* SAVE_FOUND_WHEAT =
            ", пшеница: ";
        const char* SAVE_FOUND_ACRES =
            ", земля: ";
        const char* SAVE_FOUND_SUFFIX =
            ").\n";
        const char* PROMPT_RESUME =
            "Продолжить предыдущую игру? (1 - да, 2 - начать заново): ";
        const char* SAVE_LOADED =
            "Игра успешно загружена!\n";
        const char* NEW_GAME_STARTED =
            "Начинаем новую игру.\n";
        const char* ERR_CHOICE_1_OR_2 =
            "Пожалуйста, введите 1 или 2.\n";

        // Меню в начале раунда 
        const char* MENU_CONTINUE =
            "\n1 - Продолжить правление (отдать приказы)\n";
        const char* MENU_SAVE_EXIT =
            "0 - Сохранить прогресс и выйти из игры\n";
        const char* PROMPT_ACTION =
            "Ваш выбор: ";
        const char* ERR_CHOICE_1_OR_0 =
            "Пожалуйста, введите 1 или 0.\n";

        // Ввод чисел и приказов 
        const char* ERR_EMPTY_INT =
            "Пожалуйста, введите целое число.\n";
        const char* ERR_INVALID_INT =
            "Пожалуйста, введите корректное целое число.\n";
        const char* PROMPT_ORDERS_HEADER =
            "\nЧто пожелаешь, повелитель?\n";
        const char* PROMPT_BUY_ACRES =
            "Сколько акров земли повелеваешь купить? ";
        const char* PROMPT_SELL_ACRES =
            "Сколько акров земли повелеваешь продать? ";
        const char* PROMPT_FEED_BUSHELS =
            "Сколько бушелей пшеницы повелеваешь съесть? ";
        const char* PROMPT_PLANT_ACRES =
            "Сколько акров земли повелеваешь засеять? ";
        const char* WARN_MERCY_PREFIX =
            "\nО, повелитель, пощади нас! У нас только ";
        const char* WARN_MERCY_COMMA =
            ", ";
        const char* WARN_MERCY_WHEAT_AND =
            " пшеницы и ";
        const char* WARN_MERCY_ACRES_SUFFIX =
            " земли!\n";

        // Ошибки проверки приказов 
        const char* ERR_NEGATIVE =
            "Повелитель, числа не могут быть отрицательными!";
        const char* ERR_BUY_AND_SELL =
            "Нельзя одновременно покупать и продавать землю в одном году.";
        const char* ERR_NOT_ENOUGH_LAND_SELL =
            "У нас нет столько земли для продажи.";
        const char* ERR_NOT_ENOUGH_WHEAT_BUY =
            "В амбарах недостаточно пшеницы для покупки такого количества земли.";
        const char* ERR_TREASURY_OVERFLOW =
            "Столь огромные значения невозможны для нашей казны.";
        const char* ERR_NOT_ENOUGH_LAND_PLANT =
            "Недостаточно земли для такого посева.";
        const char* ERR_NOT_ENOUGH_WORKERS =
            "У нас недостаточно людей, чтобы обработать столько земли.";
        const char* ERR_NOT_ENOUGH_WHEAT_TOTAL =
            "В амбарах недостаточно пшеницы для указанных нужд.";

        // Завершение игры и оценки 
        const char* END_EXTINCTION =
            "Весь народ Вавилона погиб. Ваше правление окончено досрочно!\n";
        const char* END_STARVATION_PREFIX =
            "За один год от голода умерло более ";
        const char* END_STARVATION_SUFFIX =
            "% населения!\nРазъяренный народ сверг вас. Ваше правление окончено досрочно!\n";
        const char* STATS_HEADER_PREFIX =
            "За ";
        const char* STATS_HEADER_SUFFIX =
            " лет правления:\n";
        const char* STATS_STARVATION =
            "Среднегодовой процент умерших от голода (P): ";
        const char* STATS_ACRES_PER_PERSON =
            "Количество акров земли на одного жителя (L): ";
        const char* GRADE_BAD =
            "Оценка: плохо.\n"
            "«Из-за вашей некомпетентности в управлении, народ устроил бунт, "
            "и изгнал вас из города. Теперь вы вынуждены влачить жалкое "
            "существование в изгнании»\n";
        const char* GRADE_SATISFACTORY =
            "Оценка: удовлетворительно.\n"
            "«Вы правили железной рукой, подобно Нерону и Ивану Грозному. "
            "Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем»\n";
        const char* GRADE_GOOD =
            "Оценка: хорошо.\n"
            "«Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, "
            "но многие хотели бы увидеть вас во главе города снова»\n";
        const char* GRADE_EXCELLENT =
            "Оценка: отлично.\n"
            "«Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше»\n";

        // Системные сообщения при выходе 
        const char* EOF_GOODBYE =
            "\nВвод завершен. До свидания!\n";
        const char* SAVE_EXIT_OK_PREFIX =
            "\nПрогресс автоматически сохранен в файл '";
        const char* SAVE_EXIT_OK_SUFFIX =
            "'. До новых встреч, повелитель!\n";
        const char* SAVE_EXIT_FAIL_PREFIX =
            "\nНе удалось сохранить прогресс в файл '";
        const char* SAVE_EXIT_FAIL_SUFFIX =
            "'.\n";
        const char* INPUT_INTERRUPTED_PREFIX =
            "\nВвод прерван. Прогресс сохранен в файл '";
        const char* INPUT_INTERRUPTED_SUFFIX =
            "'.\n";
    };

    extern const GameText text;

} // namespace hammurabi
