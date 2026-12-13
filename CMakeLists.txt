cmake_minimum_required(VERSION 3.16)
project(FoodPanda LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(FoodPandaCore STATIC
    lib/Core/DeliveryApp.cpp
    lib/Core/GetRestaurantData.cpp
    lib/Core/GetMenuData.cpp
    lib/Core/Menu/Menu.cpp
    lib/Core/Order/Order.cpp
    lib/Core/Order/Checkout.cpp
    lib/Core/Order/CheckoutReport.cpp
    lib/Core/Restaurant/RestaurantData.cpp
    lib/Core/Panel/Panel.cpp
    lib/Core/Panel/Component/Border.cpp
    lib/Core/Panel/Component/CenteredText.cpp
    lib/Core/Panel/Component/Title.cpp
    lib/Core/Panel/Component/StatusBar.cpp
    lib/Core/Panel/Component/CommandBar.cpp
    lib/Core/Panel/Restaurant/RestaurantList.cpp
    lib/Core/Panel/Restaurant/RestaurantPanel.cpp
)

target_include_directories(FoodPandaCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/Core
)

add_executable(main tools/cli/main.cpp)
target_link_libraries(main PRIVATE FoodPandaCore)

add_executable(checkout tools/cli/checkout_main.cpp)
target_link_libraries(checkout PRIVATE FoodPandaCore)
