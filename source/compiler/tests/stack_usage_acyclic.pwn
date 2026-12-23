main()
{
  first();
}

first()
{
  new values[10];
  second(values[0]);
}

second(value)
{
  new values[20];
  return value + values[0];
}
