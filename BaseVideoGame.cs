using System;
using System.Collections.Generic;

namespace game_store
{
    public abstract class BaseVideoGame : IEquatable<BaseVideoGame>, IComparable<BaseVideoGame>
    {
        protected String title;
        protected String genre;
        protected double price;
        protected List<String> description;

        private static int objectCount = 0;

        public String Title => title;

        public String Genre => genre;

        public double Price { get; private set; }

        protected BaseVideoGame(String title, String genre, double price, String description)
        {
            if (price < 0)
            {
                throw new GameStoreException("Цена игры не может быть отрицательной.");
            }

            this.title = title;
            this.genre = genre;

            Price = price;
            this.price = price;

            this.description = new List<String> { description };

            objectCount++;

            Console.WriteLine($"Конструктор BaseVideoGame: {this.title}");
        }

        protected BaseVideoGame() : this("Unknown", "Unknown", 0, "Описание отсутствует")
        {
        }

        protected BaseVideoGame(BaseVideoGame other)
        {
            title = other.title;
            genre = other.genre;
            price = other.price;
            Price = other.Price;

            description = new List<String>(other.description);

            objectCount++;

            Console.WriteLine($"Копирование BaseVideoGame: {title}");
        }

        public void ChangePrice(double newPrice)
        {
            if (newPrice < 0)
            {
                throw new GameStoreException("Новая цена не может быть отрицательной.");
            }

            Price = newPrice;
            price = newPrice;

            Console.WriteLine($"Цена игры \"{Title}\" изменена на {Price:F2}");
        }

        public virtual void Describe()
        {
            Console.WriteLine($"Игра: {Title}, жанр: {Genre}, цена: {Price:F2}");
        }

        public void ShowType()
        {
            Console.WriteLine("Тип: базовая видеоигра");
        }

        public abstract String GetPlatform();

        public abstract BaseVideoGame Clone();

        public void PrintInfo()
        {
            Describe();

            Console.WriteLine($"Платформа: {GetPlatform()}");

            Console.WriteLine($"Описание: {string.Join(", ", description)}");
        }

        public BaseVideoGame ShallowCopy()
        {
            objectCount++;

            return (BaseVideoGame)MemberwiseClone();
        }

        public void ChangeDescription(String newDescription)
        {
            description[0] = newDescription;
        }

        public void AddToCollection(List<BaseVideoGame> collection)
        {
            collection.Add(this);
        }

        public static int GetObjectCount()
        {
            return objectCount;
        }

        public void ProcessTitle()
        {
            String fullTitle = Title + " - " + Genre;

            Console.WriteLine($"Полное название: {fullTitle}");

            int position = fullTitle.IndexOf(Genre);

            if (position >= 0)
            {
                Console.WriteLine($"Жанр найден в позиции: {position}");
            }

            Console.WriteLine($"Первые символы: {Title.Substring(0, Math.Min(3, Title.Length))}");

            if (Title == "Minecraft")
            {
                Console.WriteLine("Найдена игра Minecraft.");
            }
        }

        public bool Matches(String searchTitle)
        {
            return Title == searchTitle;
        }

        public bool Matches(double searchPrice)
        {
            return Price == searchPrice;
        }

        public bool Equals(BaseVideoGame other)
        {
            if (ReferenceEquals(other, null))
            {
                return false;
            }

            return Title == other.Title && Genre == other.Genre && Price == other.Price;
        }

        public override bool Equals(object obj)
        {
            return obj is BaseVideoGame other && Equals(other);
        }

        public override int GetHashCode()
        {
            return HashCode.Combine(Title, Genre, Price);
        }

        public static bool operator ==(BaseVideoGame first, BaseVideoGame second)
        {
            if (ReferenceEquals(first, second))
            {
                return true;
            }

            if (ReferenceEquals(first, null) || ReferenceEquals(second, null))
            {
                return false;
            }

            return first.Equals(second);
        }

        public static bool operator !=(BaseVideoGame first, BaseVideoGame second)
        {
            return !(first == second);
        }

        public int CompareTo(BaseVideoGame other)
        {
            if (other == null)
            {
                return 1;
            }

            return String.Compare(Title, other.Title, StringComparison.OrdinalIgnoreCase);
        }

        public override string ToString()
        {
            return $"Игра: {Title}, жанр: {Genre}, цена: {Price:F2}";
        }

        internal String GetInternalDescription()
        {
            return string.Join(", ", description);
        }

        ~BaseVideoGame()
        {
            Console.WriteLine($"Финализатор BaseVideoGame: {title}");

            objectCount--;
        }
    }
}