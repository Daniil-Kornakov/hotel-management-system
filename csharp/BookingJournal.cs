using System.IO;

namespace HotelManagement
{
    public sealed class BookingJournal : IDisposable
    {
        private readonly StreamWriter _writer;
        private bool _disposed;

        public BookingJournal(string path)
        {
            _writer = new StreamWriter(path);

            Console.WriteLine("Файл журнала открыт.");
        }

        public void Write(string message)
        {
            _writer.WriteLine(message);
        }

        public void Dispose()
        {
            if (_disposed)
            {
                return;
            }

            _writer.Dispose();
            _disposed = true;

            Console.WriteLine("Файл журнала закрыт.");
        }
    }
}