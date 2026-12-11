using System.Text;
using HotelManagement;

Console.OutputEncoding = Encoding.UTF8;

Console.WriteLine("Лабораторная работа N 3");
Console.WriteLine("Система управления гостиницей");

Service parking = new Service(
    "Парковка", "сутки", 300,
    ServiceType.Parking);

Service breakfast = new Service(
    "Завтрак", "порция", 500,
    ServiceType.Breakfast);

Console.WriteLine("\nОсновной сценарий:");

Booking booking = new Booking(1, true);

Console.WriteLine(booking);

booking.StartStay();
booking.AddService(parking, 3);

// Проверки правил: оба действия будут отклонены.
booking.AddService(parking, 0);
booking.AddService(breakfast, 1);

booking.FinishStay();

Console.WriteLine();
Console.WriteLine(booking);

// После завершения проживания новый заказ запрещён.
booking.AddService(parking, 1);

Console.WriteLine("\nАгрегация:");

MemoryDemo.ShowAggregation(parking);

Console.WriteLine(
    "Метод работы с заказом завершён. Исходная услуга доступна:");

Console.WriteLine(parking);

Console.WriteLine("\nДве ссылки на один объект:");

ServiceOrder firstOrder = new ServiceOrder(parking, 2);
ServiceOrder secondOrder = firstOrder;

Console.WriteLine("До изменения:");
Console.WriteLine(firstOrder);

secondOrder.AddQuantity(1);

Console.WriteLine("После изменения через вторую переменную:");
Console.WriteLine(firstOrder);

Console.WriteLine(
    $"Один и тот же объект: {ReferenceEquals(firstOrder, secondOrder)}");

Console.WriteLine("\nКопирование структуры:");

ServiceQuantity firstQuantity = new ServiceQuantity(2);
ServiceQuantity secondQuantity = firstQuantity;

secondQuantity.AddQuantity(1);

Console.WriteLine($"Первая структура: {firstQuantity}");
Console.WriteLine($"Вторая структура: {secondQuantity}");

Console.WriteLine("\nОсвобождение ресурса:");

using (BookingJournal journal = new BookingJournal("booking.log"))
{
    journal.Write(booking.ToString());

    Console.WriteLine("Бронирование записано в журнал.");
}

Console.WriteLine("Вышли из блока using.");

Console.WriteLine("\nРабота сборщика мусора:");

WeakReference<Service> weakService =
    MemoryDemo.CreateTemporaryService();

Console.WriteLine("Метод завершён. Осталась только слабая ссылка.");

Console.WriteLine(
    $"До принудительной сборки объект доступен: " +
    $"{MemoryDemo.IsServiceAlive(weakService)}");

GC.Collect();
GC.WaitForPendingFinalizers();

Console.WriteLine(
    $"После принудительной сборки объект доступен: " +
    $"{MemoryDemo.IsServiceAlive(weakService)}");