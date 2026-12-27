#pragma once
namespace octagon{
constexpr const char* names[]={"Counter-Strike 2","Valorant","Apex Legends","Fortnite","PUBG","COD Warzone"};
constexpr const char* count[]={"12.679","8.124","4.398","9.681","7.289","3.216"};
constexpr const char* headlines[]={"[CS2] Grenade Prediction","[VALORANT] Vanguard Bypass","[FORTNITE] Soft Aim","[PUBG] Anti Recoil"};
constexpr const char* rows[][2]={
    {"General","Общие"},{"Launch on Windows startup","Запуск при старте Windows"},
    {"Minimize to tray on startup","Запуск сворачивается в трей"},{"Show update notifications","Показывать уведомления об обновлениях"},
    {"Language","Язык"},{"Integration","Интеграция"},{"Auto-inject when game starts","Автоинъекция при запуске игры"},
    {"Enable in-game overlay","Включение игрового наложения"},{"Game process priority","Приоритет игрового процесса"},
    {"Normal","Нормальный"},{"High","Высокий"},{"Security","Безопасность"},
    {"Automatic cleanup on exit","Автоматическая очистка следов при выходе"},
    {"Enable HWID Spoofer","Включить HWID Spoofer"},{"Self-destruct on detection of analysis","Самоуничтожение при обнаружении анализа"}};
}
