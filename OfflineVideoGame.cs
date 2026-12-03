using System;

namespace game_store
{
    public class OfflineVideoGame : BaseVideoGame, ILendable
    {
        private bool isBorrowed;

        public bool IsBorrowed => isBorrowed;

        public OfflineVideoGame(String title, String genre, double price) : base(title, genre, price, "Оффлайн-видеоигра")
        {
            Console.WriteLine($"Создана оффлайн-видеоигра: {Title}");
        }

        public OfflineVideoGame() : this("Unknown", "Unknown", 0)
        {
        }

        public OfflineVideoGame(OfflineVideoGame other) : base(other)
        {
            isBorrowed = other.isBorrowed;

            Console.WriteLine($"Копирование OfflineVideoGame: {Title}");
        }

        public override void Describe()
        {
            base.Describe();

            Console.WriteLine("Тип: оффлайн-видеоигра");
        }

        public new void ShowType()
        {
            Console.WriteLine("Тип: оффлайн-видеоигра (метод класса)");
        }

        public override String GetPlatform()
        {
            return "PC / Console";
        }

        public override BaseVideoGame Clone()
        {
            return new OfflineVideoGame(this);
        }

        public void Borrow()
        {
            if (isBorrowed)
            {
                throw new GameStoreException("Эта видеоигра уже выдана напрокат.");
            }

            isBorrowed = true;

            Console.WriteLine($"Оффлайн-игра \"{Title}\" выдана напрокат.");
        }

        public void Return()
        {
            if (!isBorrowed)
            {
                throw new GameStoreException("Нельзя вернуть игру, которая не была выдана.");
            }

            isBorrowed = false;

            Console.WriteLine($"Оффлайн-игра \"{Title}\" возвращена.");
        }
    }
}