using System;

namespace game_store
{
    public sealed class OnlineVideoGame : BaseVideoGame, ILendable
    {
        private bool isBorrowed;

        public bool IsBorrowed => isBorrowed;

        public OnlineVideoGame(String title,  String genre, double price) : base(title, genre, price, "Онлайн-видеоигра с сетевым режимом")
        {
            Console.WriteLine($"Создана онлайн-видеоигра: {Title}");
        }

        public OnlineVideoGame() : this("Unknown Online", "Online", 0)
        {
        }

        public override void Describe()
        {
            Console.WriteLine($"Онлайн-игра: {Title}, жанр: {Genre}, цена: {Price:F2}");
        }

        public new void ShowType()
        {
            Console.WriteLine("Тип: онлайн-видеоигра (метод класса)");
        }

        public override String GetPlatform()
        {
            return "Online / Multiplayer";
        }

        public override BaseVideoGame Clone()
        {
            return new OnlineVideoGame(Title, Genre, Price);
        }

        public void Borrow()
        {
            if (isBorrowed)
            {
                throw new GameStoreException("Эта онлайн-игра уже выдана напрокат.");
            }

            isBorrowed = true;

            Console.WriteLine($"Онлайн-игра \"{Title}\" выдана напрокат.");
        }

        public void Return()
        {
            if (!isBorrowed)
            {
                throw new GameStoreException("Нельзя вернуть игру, которая не была выдана.");
            }

            isBorrowed = false;

            Console.WriteLine($"Онлайн-игра \"{Title}\" возвращена.");
        }
    }
}