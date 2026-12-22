# Проект: Разработка интернет-магазина видеоигр
## Разработчик
Луканин Г. В.
## Сборка и запуск
C++:
g++ -std=c++20 -Wall main.cpp basevideogame.cpp buyer.cpp cart.cpp catalog.cpp digitallicense.cpp discount.cpp discountpricepolicy.cpp genre.cpp library.cpp offlinevideogame.cpp onlinevideogame.cpp order.cpp orderitem.cpp payment.cpp regularpricepolicy.cpp -o app && ./app

C#:
dotnet new console -o csharp
dotnet build csharp
dotnet run --project csharp 