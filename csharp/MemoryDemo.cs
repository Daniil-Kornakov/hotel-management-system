using System.Runtime.CompilerServices;

namespace HotelManagement
{
    public static class MemoryDemo
    {
        public static void ShowAggregation(Service service)
        {
            ServiceOrder order = new ServiceOrder(service, 2);

            Console.WriteLine("Заказ использует переданную услугу:");
            Console.WriteLine(order);
        }

        [MethodImpl(MethodImplOptions.NoInlining)]
        public static WeakReference<Service> CreateTemporaryService()
        {
            Service service = new Service(
                "Временная услуга", "штука", 100);

            return new WeakReference<Service>(service);
        }

        [MethodImpl(MethodImplOptions.NoInlining)]
        public static bool IsServiceAlive(WeakReference<Service> reference)
        {
            return reference.TryGetTarget(out _);
        }
    }
}