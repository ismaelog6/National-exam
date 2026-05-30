<?php
include 'db.php';
$nit=Json_decode(file_get_contents('php://input'),true);
if($nit){
    $distance=$nit['distance'];
    $status=$nit['status'];
    $insert=mysqli_query($conn,"insert into iot_sec(distance,status)values('$distance','$status')");
    if($insert){
        echo "QUERY OK";
    }
    else{
        echo "Failed To Insert Data";
    }
}
else {
    echo "No data received";
}
?>