puts N=rand(2..5)
puts N.times.map{rand(0..5)}*' ';
(2..N).map{|u|
  puts [rand(1..u-1),u]*' ';
}

