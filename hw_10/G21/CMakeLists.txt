add_executable(G21 main.c)

# Переопределяем требуемый стандарт языка
target_compile_features(G21 PRIVATE c_std_11)

# Подключаем предупреждения и, при необходимости, санитайзеры.
enable_common_checks(G21)