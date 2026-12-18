using System.Text;
using HotelManagement;
using ServiceList = System.Collections.Generic.List<HotelManagement.BaseService>;

Console.OutputEncoding = Encoding.UTF8;

Console.WriteLine("Лабораторная работа N 4. Часть 2");
Console.WriteLine("Система управления гостиницей");

RegularService parking = new RegularService("Парковка", "сутки", 300);
BreakfastService breakfast = new BreakfastService(500);

Console.WriteLine("\nОсновной сценарий:");

Booking luxuryBooking = new Booking(1, true);

Console.WriteLine(luxuryBooking);

luxuryBooking.StartStay();
luxuryBooking.AddService(parking, 3);
luxuryBooking.AddService(parking, 0);
luxuryBooking.AddService(breakfast, 1);

parking.SetPrice(400);

Console.WriteLine($"Новая цена парковки: {parking.Price} руб.");

luxuryBooking.FinishStay();
Console.WriteLine(luxuryBooking);

luxuryBooking.AddService(parking, 1);

Console.WriteLine("\nБронирование стандартного номера:");

Booking standardBooking = new Booking(2, false);

standardBooking.StartStay();
standardBooking.AddService(breakfast, 1);
standardBooking.FinishStay();

Console.WriteLine(standardBooking);

Console.WriteLine("\nПолиморфизм:");

ServiceList services = new ServiceList
{
    new RegularService("Стирка", "вещь", 200),
    new BreakfastService(500)
};

foreach (BaseService service in services)
{
    Console.WriteLine(service);
}

Console.WriteLine("\nПоверхностное копирование:");

RegularService original = new RegularService("Парковка", "сутки", 300);
BaseService shallowCopy = original.ShallowCopy();

shallowCopy.SetPrice(400);

Console.WriteLine($"Оригинал: {original.Price}");
Console.WriteLine($"Копия: {shallowCopy.Price}");

Console.WriteLine("\nГлубокое копирование:");

RegularService deepCopy = new RegularService(original);

Console.WriteLine($"Равны по содержимому: {original.Equals(deepCopy)}");

Console.WriteLine(
    $"Хеш-коды совпадают: {original.GetHashCode() == deepCopy.GetHashCode()}");

Console.WriteLine(
    $"Один и тот же объект: {ReferenceEquals(original, deepCopy)}");

deepCopy.SetPrice(500);

Console.WriteLine($"Оригинал: {original.Price}");
Console.WriteLine($"Копия: {deepCopy.Price}");

Console.WriteLine(
    $"Равны после изменения цены: {original.Equals(deepCopy)}");

Console.WriteLine("\nКлонирование:");

BaseService clone = original.Clone();

clone.SetPrice(600);

Console.WriteLine($"Оригинал: {original.Price}");
Console.WriteLine($"Клон: {clone.Price}");

Console.WriteLine("\nКонструктор по умолчанию:");

RegularService defaultService = new RegularService();

Console.WriteLine(defaultService);

Console.WriteLine("\nРабота со строками:");

string name = parking.Name;
string unit = parking.Unit;

string description = name + " (" + unit + ")";

Console.WriteLine($"Конкатенация: {description}");

int position = description.IndexOf(unit, StringComparison.Ordinal);

if (position >= 0)
{
    Console.WriteLine($"Позиция подстроки: {position}");

    Console.WriteLine(
        $"Подстрока: {description.Substring(position, unit.Length)}");
}

Console.WriteLine(
    $"Совпадение названия: {(name == "Парковка" ? "да" : "нет")}");

Console.WriteLine("\nСтатический счётчик:");

Console.WriteLine(
    $"Всего создано объектов услуг: {BaseService.GetCreatedCount()}");

Console.WriteLine("\nКонец демонстрации.");